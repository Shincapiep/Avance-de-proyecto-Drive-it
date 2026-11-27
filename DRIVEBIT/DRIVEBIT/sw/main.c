/*
 * DRIVEBIT - Modo 1: botones y LCD 16x2 I2C.
 * Preparado para PruebaFinal / plataforma_reflejos_final.
 *
 * Boton 5: selecciona y confirma el modo 1 con dos pulsaciones.
 * Boton 6: vuelve al menu inicial desde cualquier estado.
 * Botones 1 a 4: seleccionan dificultad; repetir para confirmar.
 */
#include <stdint.h>
#include "xparameters.h"
#include "xil_io.h"
#include "xil_printf.h"
#include "xiic_l.h"
#include "sleep.h"

#define GPIO_BASE XPAR_AXI_GPIO_0_BASEADDR
#define IIC_BASE XPAR_AXI_IIC_0_BASEADDR
#define LED_DATA (GPIO_BASE + 0x00U)
#define LED_DIR (GPIO_BASE + 0x04U)
#define BOTON_DATA (GPIO_BASE + 0x08U)
#define BOTON_DIR (GPIO_BASE + 0x0CU)
#define MASCARA 0x3FU
#define LED_AZUL (1U << 4)
#define BOTON_5 (1U << 4)
#define BOTON_6 (1U << 5)
#define LCD_DIRECCION 0x27U
#define LCD_RS 0x01U
#define LCD_E 0x04U
#define LCD_LUZ 0x08U

/* Temporizador global del Cortex-A9; para Zybo Z7-10 a 666.666667 MHz. */
#define TIMER_BASE XPAR_GLOBAL_TIMER_BASEADDR
#define TIMER_BAJO (TIMER_BASE + 0x00U)
#define TIMER_ALTO (TIMER_BASE + 0x04U)
#define TIMER_CONTROL (TIMER_BASE + 0x08U)
#define TIMER_HZ (666666667ULL / 2ULL)
#define REBOTE_MS 20U
#define PREPARACION_MS 3000U
#define MAX_ACIERTOS 10U

typedef enum {
    MENU_MODO, MODO_CONFIRMADO, MENU_DIFICULTAD,
    PREPARACION, JUGANDO, RESULTADO
} Estado;

typedef struct {
    unsigned int crudo;
    unsigned int estable;
    uint64_t cambio;
} Boton;

static const unsigned int limites_ms[4] = {2000U, 1500U, 1000U, 500U};
static const char *nombres[4] = {"FACIL", "INTERMEDIO", "DIFICIL", "MUY DIFICIL"};
static uint32_t semilla = 0xA341316CU;
static int lcd_activa = 1;

static uint64_t ticks(unsigned int ms)
{
    return (TIMER_HZ * (uint64_t)ms) / 1000ULL;
}

static uint64_t tiempo(void)
{
    uint32_t alto1, bajo, alto2;
    do {
        alto1 = Xil_In32(TIMER_ALTO);
        bajo = Xil_In32(TIMER_BAJO);
        alto2 = Xil_In32(TIMER_ALTO);
    } while (alto1 != alto2);
    return ((uint64_t)alto1 << 32) | bajo;
}

static void lcd_expansor(u8 valor)
{
    if (lcd_activa &&
        XIic_Send(IIC_BASE, LCD_DIRECCION, &valor, 1U, XIIC_STOP) != 1U) {
        lcd_activa = 0;
        xil_printf("Error I2C: revise LCD y conexiones.\r\n");
    }
}

static void lcd_nibble(u8 nibble, u8 modo)
{
    u8 valor = (nibble & 0xF0U) | LCD_LUZ | modo;
    lcd_expansor(valor);
    lcd_expansor(valor | LCD_E);
    usleep(2);
    lcd_expansor(valor);
    usleep(50);
}

static void lcd_byte(u8 valor, u8 modo)
{
    lcd_nibble(valor & 0xF0U, modo);
    lcd_nibble((u8)(valor << 4), modo);
}

static void lcd_comando(u8 comando)
{
    lcd_byte(comando, 0U);
    if (comando == 0x01U || comando == 0x02U)
        usleep(2000);
}

/* Se rellenan las 16 posiciones para borrar restos del texto anterior. */
static void lcd_fila(unsigned int fila, const char *texto)
{
    unsigned int i;
    int terminado = 0;
    lcd_comando(fila == 0U ? 0x80U : 0xC0U);
    for (i = 0; i < 16U; i++) {
        u8 caracter = ' ';
        if (!terminado) {
            if (*texto == '\0')
                terminado = 1;
            else
                caracter = (u8)*texto++;
        }
        lcd_byte(caracter, LCD_RS);
    }
}

static void lcd_iniciar(void)
{
    usleep(50000);
    lcd_nibble(0x30U, 0U);
    usleep(5000);
    lcd_nibble(0x30U, 0U);
    usleep(200);
    lcd_nibble(0x30U, 0U);
    lcd_nibble(0x20U, 0U);
    lcd_comando(0x28U);
    lcd_comando(0x0CU);
    lcd_comando(0x06U);
    lcd_comando(0x01U);
}

static void leds(unsigned int mascara)
{
    Xil_Out32(LED_DATA, mascara & MASCARA);
}

static unsigned int leer_pulsaciones(Boton *botones, uint64_t ahora)
{
    unsigned int lectura = Xil_In32(BOTON_DATA) & MASCARA;
    unsigned int pulsaciones = 0U;
    unsigned int i;
    for (i = 0U; i < 6U; i++) {
        unsigned int actual = (lectura >> i) & 1U;
        if (actual != botones[i].crudo) {
            botones[i].crudo = actual;
            botones[i].cambio = ahora;
        }
        if (actual != botones[i].estable &&
            ahora - botones[i].cambio >= ticks(REBOTE_MS)) {
            botones[i].estable = actual;
            if (actual == 0U)
                pulsaciones |= 1U << i;
        }
    }
    return pulsaciones;
}

static int nuevo_objetivo(int anterior)
{
    semilla ^= semilla << 13;
    semilla ^= semilla >> 17;
    semilla ^= semilla << 5;
    if (anterior < 0)
        return (int)(semilla % 4U);
    return (anterior + 1 + (int)(semilla % 3U)) % 4;
}

static void menu_inicial(void)
{
    leds(LED_AZUL);
    lcd_fila(0U, "BIENVENIDO A");
    lcd_fila(1U, "DRIVEBIT  BTN5");
    xil_printf("\r\nDRIVEBIT: pulse boton 5 para seleccionar modo 1\r\n");
}

static void menu_dificultad(void)
{
    leds(LED_AZUL);
    lcd_fila(0U, "MODO 1: BOTONES");
    lcd_fila(1U, "ELIJA NIVEL 1-4");
    xil_printf("Seleccione dificultad con botones 1-4\r\n");
}

static void mostrar_marcador(unsigned int aciertos)
{
    char linea[] = "ACIERTOS: 00/10";
    linea[10] = (char)('0' + aciertos / 10U);
    linea[11] = (char)('0' + aciertos % 10U);
    lcd_fila(0U, "MODO 1: JUEGO");
    lcd_fila(1U, linea);
}

int main(void)
{
    Boton botones[6];
    Estado estado = MENU_MODO;
    unsigned int seleccionado_modo = 0U, aciertos = 0U, i;
    int dificultad = -1, objetivo = -1;
    uint64_t inicio = 0ULL, ahora;
    unsigned int lectura;

    Xil_Out32(LED_DIR, 0U);
    Xil_Out32(BOTON_DIR, MASCARA);
    Xil_Out32(TIMER_CONTROL, (Xil_In32(TIMER_CONTROL) & ~(0xFFU << 8)) | 1U);
    ahora = tiempo();
    lectura = Xil_In32(BOTON_DATA) & MASCARA;
    for (i = 0U; i < 6U; i++) {
        botones[i].crudo = (lectura >> i) & 1U;
        botones[i].estable = botones[i].crudo;
        botones[i].cambio = ahora;
    }
    lcd_iniciar();
    menu_inicial();

    while (1) {
        unsigned int pulsaciones;
        ahora = tiempo();
        pulsaciones = leer_pulsaciones(botones, ahora);

        /* Boton 6 tiene prioridad en cualquier estado. */
        if (pulsaciones & BOTON_6) {
            estado = MENU_MODO;
            seleccionado_modo = 0U;
            dificultad = -1;
            objetivo = -1;
            aciertos = 0U;
            menu_inicial();
            usleep(1000);
            continue;
        }

        if (estado == MENU_MODO) {
            if (pulsaciones & BOTON_5) {
                if (!seleccionado_modo) {
                    seleccionado_modo = 1U;
                    leds(LED_AZUL);
                    lcd_fila(0U, "MODO 1: BOTONES");
                    lcd_fila(1U, "BTN5 CONFIRMAR");
                } else {
                    estado = MODO_CONFIRMADO;
                    leds(0U);
                    lcd_fila(0U, "MODO 1");
                    lcd_fila(1U, "CONFIRMADO");
                    inicio = tiempo();
                }
            }
        } else if (estado == MODO_CONFIRMADO) {
            if (ahora - inicio >= ticks(1200U)) {
                estado = MENU_DIFICULTAD;
                dificultad = -1;
                menu_dificultad();
            }
        } else if (estado == MENU_DIFICULTAD) {
            for (i = 0U; i < 4U; i++) {
                if (!(pulsaciones & (1U << i)))
                    continue;
                if (dificultad != (int)i) {
                    dificultad = (int)i;
                    leds(LED_AZUL | (1U << i));
                    lcd_fila(0U, nombres[i]);
                    lcd_fila(1U, "REPITA PARA OK");
                    xil_printf("Nivel %s: pulse otra vez\r\n", nombres[i]);
                } else {
                    semilla ^= (uint32_t)ahora ^ (uint32_t)(ahora >> 32);
                    if (semilla == 0U)
                        semilla = 0xA341316CU;
                    estado = PREPARACION;
                    aciertos = 0U;
                    objetivo = -1;
                    leds(1U << i);
                    lcd_fila(0U, "NIVEL CONFIRMADO");
                    lcd_fila(1U, "INICIA EN 3 S");
                    inicio = tiempo();
                }
                break;
            }
        } else if (estado == PREPARACION) {
            if (ahora - inicio >= ticks(PREPARACION_MS)) {
                mostrar_marcador(aciertos);
                objetivo = nuevo_objetivo(objetivo);
                leds(1U << objetivo);
                inicio = tiempo();
                estado = JUGANDO;
                xil_printf("Comienza el juego\r\n");
            }
        } else if (estado == JUGANDO) {
            /* Tiempo limite: el LED permanece encendido hasta acertar o vencer. */
            if (ahora - inicio >= ticks(limites_ms[dificultad])) {
                estado = RESULTADO;
                leds(0U);
                lcd_fila(0U, "TIEMPO AGOTADO");
                {
                    char linea[] = "ACIERTOS: 00/10";
                    linea[10] = (char)('0' + aciertos / 10U);
                    linea[11] = (char)('0' + aciertos % 10U);
                    lcd_fila(1U, linea);
                }
                xil_printf("Tiempo agotado: %u/10\r\n", aciertos);
                inicio = tiempo();
            } else if (pulsaciones & (1U << objetivo)) {
                aciertos++;
                xil_printf("Acierto: %u/10\r\n", aciertos);
                if (aciertos == MAX_ACIERTOS) {
                    estado = RESULTADO;
                    leds(0U);
                    lcd_fila(0U, "GANASTE!");
                    lcd_fila(1U, "ACIERTOS: 10/10");
                    inicio = tiempo();
                } else {
                    mostrar_marcador(aciertos);
                    objetivo = nuevo_objetivo(objetivo);
                    leds(1U << objetivo);
                    inicio = tiempo();
                }
            }
        } else if (estado == RESULTADO) {
            if (ahora - inicio >= ticks(3000U)) {
                estado = MENU_DIFICULTAD;
                dificultad = -1;
                objetivo = -1;
                aciertos = 0U;
                menu_dificultad();
            }
        }
        usleep(1000);
    }
}
