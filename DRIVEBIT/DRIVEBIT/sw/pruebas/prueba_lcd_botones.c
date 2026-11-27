#include "xparameters.h"
#include "xil_io.h"
#include "xil_printf.h"
#include "xiic_l.h"
#include "sleep.h"

/* Prueba de seis botones activos en bajo y LCD 16x2 con PCF8574. */
#define GPIO_BASE      XPAR_AXI_GPIO_0_BASEADDR
#define IIC_BASE       XPAR_AXI_IIC_0_BASEADDR
#define LED_DATA       (GPIO_BASE + 0x00U)
#define LED_DIR        (GPIO_BASE + 0x04U)
#define BOTON_DATA     (GPIO_BASE + 0x08U)
#define BOTON_DIR      (GPIO_BASE + 0x0CU)
#define MASCARA        0x3FU
#define LCD_DIRECCION  0x27U /* Direccion de 7 bits; cambiar si es necesario. */

/* Mapeo habitual del adaptador: P0=RS, P1=RW, P2=E,
   P3=luz de fondo y P4-P7=datos. RW permanece en cero. */
#define LCD_RS         0x01U
#define LCD_E          0x04U
#define LCD_LUZ        0x08U

static int lcd_activa = 1;

static void lcd_expansor(u8 valor)
{
    if (lcd_activa && XIic_Send(IIC_BASE, LCD_DIRECCION, &valor, 1,
                                XIIC_STOP) != 1U) {
        lcd_activa = 0;
        xil_printf("Error I2C: revise direccion y conexiones.\r\n");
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
    lcd_byte(comando, 0);
    if (comando == 0x01U || comando == 0x02U)
        usleep(2000);
}

static void lcd_texto(const char *texto)
{
    while (*texto != '\0')
        lcd_byte((u8)*texto++, LCD_RS);
}

static void lcd_fila(unsigned int fila, const char *texto)
{
    lcd_comando(fila == 0U ? 0x80U : 0xC0U);
    lcd_texto(texto);
}

static void lcd_iniciar(void)
{
    usleep(50000);
    lcd_nibble(0x30U, 0);
    usleep(5000);
    lcd_nibble(0x30U, 0);
    usleep(200);
    lcd_nibble(0x30U, 0);
    lcd_nibble(0x20U, 0);
    lcd_comando(0x28U); /* 4 bits, 2 filas. */
    lcd_comando(0x0CU); /* Pantalla activa, sin cursor. */
    lcd_comando(0x06U);
    lcd_comando(0x01U);
}

int main(void)
{
    unsigned int anterior = 0xFFFFFFFFU;

    Xil_Out32(LED_DIR, 0x00U);
    Xil_Out32(BOTON_DIR, MASCARA);
    Xil_Out32(LED_DATA, 0U);

    xil_printf("\r\nPrueba LCD y 6 botones\r\n");
    lcd_iniciar();
    lcd_fila(0, "BOTONES 1 A 6  ");

    while (1) {
        /* Se esperan 20 ms y se confirma la lectura para evitar rebotes. */
        unsigned int lectura = Xil_In32(BOTON_DATA) & MASCARA;
        usleep(20000);
        if (lectura != (Xil_In32(BOTON_DATA) & MASCARA))
            continue;

        /* Un 0 indica pulsacion. Cada LED sigue a su boton. */
        unsigned int pulsados = (~lectura) & MASCARA;
        if (pulsados != anterior) {
            char linea[17] = "PULSADOS: ------";
            unsigned int i;
            Xil_Out32(LED_DATA, pulsados);
            for (i = 0; i < 6U; i++) {
                if (pulsados & (1U << i))
                    linea[10U + i] = (char)('1' + i);
            }
            lcd_fila(1, linea);
            xil_printf("%s\r\n", linea);
            anterior = pulsados;
        }
    }
}
