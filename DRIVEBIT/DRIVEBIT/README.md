# DRIVEBIT: entrenador de tiempos de reacción para conductores sobre FPGA

- **Asignatura:** Electrónica Digital II
- **Semestre:** 2026-2
- **Docente:** Diego Alexander Tibaduiza Burgos
- **Plataforma:** Digilent Zybo Z7-10 (SoC Zynq-7000, `xc7z010clg400-1`)

## Integrantes del equipo

- **Samuel Hincapie Perilla**
- **Eduardo Felipe Camacho Lara**
- **Gabriel Alberto Rodríguez Rincón**

---

## Contenido

1. [Descripción del proyecto](#1-descripción-del-proyecto)
2. [Objetivos](#2-objetivos)
3. [Estado de avance](#3-estado-de-avance)
4. [Interfaz física: diseño y fabricación de la consola](#4-interfaz-física-diseño-y-fabricación-de-la-consola)
5. [Arquitectura de hardware (SoC en Vivado)](#5-arquitectura-de-hardware-soc-en-vivado)
6. [Software: unidad de control y lógica de entrenamiento](#6-software-unidad-de-control-y-lógica-de-entrenamiento)
7. [Pruebas y evidencias](#7-pruebas-y-evidencias)
8. [Trabajo pendiente](#8-trabajo-pendiente)
9. [Estructura del repositorio](#9-estructura-del-repositorio)

---

## 1. Descripción del proyecto

**DRIVEBIT** es una plataforma digital para el entrenamiento psicomotor de conductores. Mide el tiempo de reacción y la coordinación mano-pie mediante ejercicios en los que el usuario debe responder a estímulos visuales en un tiempo límite.

El sistema se implementa sobre la Zybo Z7-10 con una arquitectura de procesador establecida: el procesador **ARM Cortex-A9** del Zynq-7000 ejecuta la lógica de entrenamiento en C, y los periféricos de entrada y salida se implementan en la lógica programable (PL) y se conectan al procesador mediante el bus **AXI**.

Todo se integra en una consola de MDF con forma de puesto de conducción:

| Periférico | Tipo | Función |
|---|---|---|
| 6 botones arcade con LED | Entrada / salida | Respuesta del usuario y estímulo luminoso |
| LCD 16×2 con adaptador I2C (PCF8574) | Salida | Menús, instrucciones y puntaje |
| Encoder rotativo KY-040 en el volante | Entrada | Dirección de giro del volante |
| 2 pedales (freno y acelerador) | Entrada | Coordinación mano-pie |
| 4 sensores infrarrojos | Entrada | Detección adicional de respuesta |
| Servomotor tipo tacómetro | Salida | Indicador analógico del puntaje |

### Modos de entrenamiento

| Modo | Descripción | Estado |
|---|---|---|
| **1. Reflejo (botones)** | Se enciende el LED de un botón al azar y el usuario debe presionarlo antes de que se agote el tiempo límite | **Implementado y probado en la FPGA** |
| 2. Lógico | Patrones de bits que el usuario debe reproducir | Pendiente |
| 3. Manejo | Órdenes de conducción en la LCD que se responden con volante y pedales | Pendiente |

---

## 2. Objetivos

### Objetivo general

Diseñar e implementar en FPGA una plataforma digital orientada al entrenamiento psicomotor y la medición del tiempo de reacción, basada en una arquitectura de procesador establecida.

### Objetivos específicos

1. Diseñar e integrar la interfaz física del sistema.
2. Desarrollar la unidad de control y la lógica de entrenamiento.
3. Implementar los módulos de procesamiento temporal y almacenamiento de datos.
4. Integrar y verificar el funcionamiento de la arquitectura digital.
5. Evaluar el desempeño del prototipo mediante ejercicios de entrenamiento.

---

## 3. Estado de avance

| # | Objetivo específico | Logrado | Pendiente | Avance |
|---|---|---|---|---|
| 1 | Interfaz física | Bosquejo, diseño en AutoCAD, visualización 3D, corte láser en MDF de 3 mm y prueba de ajuste de los botones. Asignación de pines de todos los periféricos | Ensamble final y cableado dentro de la consola | 60 % |
| 2 | Unidad de control y lógica de entrenamiento | Máquina de estados completa del modo 1: menú, selección de modo, 4 niveles de dificultad, juego y resultado | Modos 2 y 3 | 45 % |
| 3 | Procesamiento temporal y almacenamiento | Base de tiempo con el temporizador global del Cortex-A9, antirrebote por software de 20 ms, tiempos límite por nivel y conteo de aciertos | Guardar y mostrar el tiempo de reacción de cada respuesta y su promedio | 40 % |
| 4 | Integración y verificación de la arquitectura | SoC con PS, 3 AXI GPIO, AXI IIC y AXI Timer; restricciones de todos los periféricos; bitstream y plataforma en Vitis; modo 1 verificado en la tarjeta | Software para encoder, pedales, sensores IR y servomotor | 65 % |
| 5 | Evaluación del desempeño | Pruebas funcionales preliminares en Arduino y en la FPGA | Pruebas con usuarios y análisis de los tiempos | 15 % |

---

## 4. Interfaz física: diseño y fabricación de la consola

### 4.1 Idea inicial

La consola se pensó como un puesto de conducción: en la parte superior, la LCD y el botón 1; en el escalón intermedio, los botones 2 a 5; en la parte frontal inclinada, el volante con el encoder; y en el costado, las conexiones y la palanca.

![Bosquejo inicial](imgs/bosquejo_idea.jpg)

### 4.2 Diseño en CAD y visualización 3D

Las piezas se diseñaron en AutoCAD con uniones tipo *finger joint* para ensamblarlas sin tornillos. El diseño incluye los agujeros de 33 mm para los botones arcade, la ventana de la LCD (8 × 3,5 cm de marco externo y 7 × 2,5 cm de área visible) y el volante.

![Diseño en AutoCAD](imgs/diseno_autocad.jpg)

![Visualización 3D](imgs/visualizacion_3d.jpg)

### 4.3 Corte láser

Las piezas se cortaron en láser en MDF de 3 mm.

![Piezas cortadas en láser](imgs/corte_laser.jpg)

### 4.4 Prueba de ajuste

Se verificó que los botones arcade de 33 mm ajustan correctamente en los agujeros cortados.

![Prueba de ajuste de los botones](imgs/prueba_ajuste.png)

---

## 5. Arquitectura de hardware (SoC en Vivado)

### 5.1 Diagrama de bloques

El hardware se diseñó con el *Block Design* de Vivado. El procesador (PS) es el único maestro del bus y accede a cinco periféricos en la lógica programable a través de un **AXI SmartConnect**.

```mermaid
flowchart LR
    PS["ZYNQ7 Processing System<br/>ARM Cortex-A9 · 666,67 MHz<br/>FCLK_CLK0 = 50 MHz"]
    RST["Processor System Reset"]
    SMC["AXI SmartConnect"]
    G0["axi_gpio_0<br/>0x4120_0000"]
    G1["axi_gpio_1<br/>0x4121_0000"]
    G2["axi_gpio_2<br/>0x4122_0000"]
    IIC["axi_iic_0<br/>0x4160_0000"]
    TMR["axi_timer_0<br/>0x4280_0000"]

    PS -- "M_AXI_GP0" --> SMC
    PS -. "FCLK_RESET0_N" .-> RST
    SMC --> G0 & G1 & G2 & IIC & TMR

    G0 -- "canal 1 (salida, 6 bits)" --> LED["leds_12V[5:0]<br/>LEDs de los botones"]
    BTN["botones_n[5:0]<br/>6 botones arcade"] -- "canal 2 (entrada, 6 bits)" --> G0
    IR["sensores_ir[3:0]"] -- "canal 1 (entrada, 4 bits)" --> G1
    PED["pedales_n[1:0]<br/>freno y acelerador"] -- "canal 2 (entrada, 2 bits)" --> G1
    ENC["encoder[2:0]<br/>KY-040"] -- "canal 1 (entrada, 3 bits)" --> G2
    IIC <-- "SDA / SCL · 100 kHz" --> LCD["LCD 16×2<br/>PCF8574 (0x27)"]
    TMR -- "pwm0" --> SERVO["servo_pwm<br/>servomotor"]
```

> _[Agregar captura del Block Design de Vivado: `imgs/block_design.png`]_

### 5.2 Bloques del sistema

| Bloque | Función |
|---|---|
| **ZYNQ7 Processing System** | Procesador ARM Cortex-A9 a 666,67 MHz. Entrega a la PL el reloj `FCLK_CLK0` de 50 MHz, el reset y el puerto maestro `M_AXI_GP0` |
| **Processor System Reset** | Sincroniza el reset del PS con el reloj de 50 MHz y lo distribuye a los periféricos |
| **AXI SmartConnect** | Interconecta el procesador con los cinco periféricos según la dirección de cada acceso |
| **axi_gpio_0** (doble canal) | Canal 1: 6 salidas para los LEDs de los botones. Canal 2: 6 entradas para los botones |
| **axi_gpio_1** (doble canal) | Canal 1: 4 entradas para los sensores IR. Canal 2: 2 entradas para los pedales |
| **axi_gpio_2** | 3 entradas para el encoder del volante |
| **axi_iic_0** | Controlador I2C a 100 kHz para la LCD |
| **axi_timer_0** | Temporizador con salida PWM (`pwm0`) para el servomotor |

### 5.3 Mapa de direcciones

Tomado del archivo `hw/Entrenador_Reflejos_Final.xsa`. Cada periférico ocupa 4 KB en la región del puerto `M_AXI_GP0`.

| Periférico | Dirección base | Dirección final | Rango |
|---|---|---|---|
| `axi_gpio_0` | `0x4120_0000` | `0x4120_0FFF` | 4K |
| `axi_gpio_1` | `0x4121_0000` | `0x4121_0FFF` | 4K |
| `axi_gpio_2` | `0x4122_0000` | `0x4122_0FFF` | 4K |
| `axi_iic_0` | `0x4160_0000` | `0x4160_0FFF` | 4K |
| `axi_timer_0` | `0x4280_0000` | `0x4280_0FFF` | 4K |

> _[Agregar captura del Address Editor de Vivado: `imgs/address_editor.png`]_

Registros del AXI GPIO usados por el programa:

| Desplazamiento | Registro | Uso en `axi_gpio_0` |
|---|---|---|
| `0x00` | `GPIO_DATA` | Escritura de los LEDs |
| `0x04` | `GPIO_TRI` | Dirección del canal 1 (0 = salida) |
| `0x08` | `GPIO2_DATA` | Lectura de los botones |
| `0x0C` | `GPIO2_TRI` | Dirección del canal 2 (1 = entrada) |

### 5.4 Asignación de pines (`hw/reflejos.xdc`)

Todos los periféricos externos se conectan a los puertos Pmod de la PL (JC, JD y JE). Las entradas de botones, pedales y encoder tienen la resistencia de *pull-up* interna habilitada, porque son activas en bajo: al presionarlas se conectan a tierra.

| Señal | Pin | Pmod | Periférico |
|---|---|---|---|
| `botones_n[0]` / `leds_12V[0]` | W16 / V12 | JE2 / JE1 | Botón 1 y su LED |
| `botones_n[1]` / `leds_12V[1]` | H15 / J15 | JE4 / JE3 | Botón 2 y su LED |
| `botones_n[2]` / `leds_12V[2]` | U17 / V13 | JE8 / JE7 | Botón 3 y su LED |
| `botones_n[3]` / `leds_12V[3]` | Y17 / T17 | JE10 / JE9 | Botón 4 y su LED |
| `botones_n[4]` / `leds_12V[4]` | V15 / W15 | JC1 / JC2 | Botón 5 y su LED |
| `botones_n[5]` / `leds_12V[5]` | T11 / T10 | JC3 / JC4 | Botón 6 y su LED |
| `sensores_ir[0..3]` | W14, Y14, T12, U12 | JC7–JC10 | Sensores infrarrojos |
| `pedales_n[0..1]` | T14, T15 | JD1, JD2 | Pedales |
| `encoder[0..2]` | P14, R14, U14 | JD3, JD4, JD7 | Encoder KY-040 |
| `servo_pwm` | U15 | JD8 | Servomotor |
| `lcd_i2c_sda` / `lcd_i2c_scl` | V17 / V18 | JD9 / JD10 | LCD I2C |

---

## 6. Software: unidad de control y lógica de entrenamiento

El programa (`sw/main.c`) se ejecuta en el Cortex-A9 sin sistema operativo (*standalone*) y se desarrolló en Vitis sobre la plataforma generada a partir del `.xsa`.

### 6.1 Máquina de estados del modo 1

```mermaid
stateDiagram-v2
    [*] --> MENU_MODO
    MENU_MODO --> MENU_MODO: BTN5 (1.ª vez) muestra el modo
    MENU_MODO --> MODO_CONFIRMADO: BTN5 (2.ª vez)
    MODO_CONFIRMADO --> MENU_DIFICULTAD: 1,2 s
    MENU_DIFICULTAD --> MENU_DIFICULTAD: BTN1-4 (1.ª vez) muestra el nivel
    MENU_DIFICULTAD --> PREPARACION: mismo botón (2.ª vez)
    PREPARACION --> JUGANDO: 3 s
    JUGANDO --> JUGANDO: acierto (< 10)
    JUGANDO --> RESULTADO: 10 aciertos o tiempo agotado
    RESULTADO --> MENU_DIFICULTAD: 3 s
    note right of MENU_MODO: BTN6 vuelve a MENU_MODO desde cualquier estado
```

| Estado | Qué muestra la LCD | Qué hace |
|---|---|---|
| `MENU_MODO` | "BIENVENIDO A / DRIVEBIT BTN5" | Espera dos pulsaciones del botón 5 para seleccionar y confirmar el modo 1 |
| `MODO_CONFIRMADO` | "MODO 1 / CONFIRMADO" | Pausa de 1,2 s |
| `MENU_DIFICULTAD` | "ELIJA NIVEL 1-4" | Los botones 1 a 4 eligen el nivel; repetir el mismo botón lo confirma |
| `PREPARACION` | "INICIA EN 3 S" | Cuenta 3 s antes de empezar |
| `JUGANDO` | "ACIERTOS: nn/10" | Enciende un LED al azar y espera que el usuario presione ese botón antes del tiempo límite |
| `RESULTADO` | "GANASTE!" o "TIEMPO AGOTADO" con los aciertos | Muestra el resultado durante 3 s |

Niveles de dificultad (tiempo límite para cada respuesta):

| Botón | Nivel | Tiempo límite |
|---|---|---|
| 1 | Fácil | 2000 ms |
| 2 | Intermedio | 1500 ms |
| 3 | Difícil | 1000 ms |
| 4 | Muy difícil | 500 ms |

### 6.2 Base de tiempo

Las mediciones de tiempo usan el **temporizador global de 64 bits** del Cortex-A9, que cuenta a la mitad de la frecuencia del procesador:

$$f_{timer} = \frac{f_{CPU}}{2} = \frac{666{,}67\ \text{MHz}}{2} = 333{,}33\ \text{MHz} \quad\Rightarrow\quad T = 3\ \text{ns}$$

La función `ticks(ms)` convierte milisegundos en cuentas del temporizador:

$$N = \frac{f_{timer} \cdot t_{ms}}{1000}$$

Por ejemplo, el nivel muy difícil (500 ms) corresponde a $N = 333{,}33 \times 10^{6} \times 0{,}5 \approx 1{,}67 \times 10^{8}$ cuentas.

Como el contador es de 64 bits, la función `tiempo()` lee la parte alta, la baja y otra vez la alta, y repite si la parte alta cambió en medio de la lectura. Así se evita leer un valor incoherente cuando la parte baja se desborda.

### 6.3 Lectura de botones y antirrebote

Los botones son activos en bajo, así que una pulsación se detecta cuando el bit leído pasa a 0. Para cada botón, `leer_pulsaciones()` guarda el último valor leído y el instante en que cambió. Un cambio solo se acepta cuando el valor se mantiene estable durante **20 ms**; de esta forma, cada pulsación produce un solo evento aunque el contacto rebote.

### 6.4 Selección aleatoria del objetivo

El botón objetivo se elige con un generador pseudoaleatorio **xorshift32**. La semilla se mezcla con el valor del temporizador en el instante en que el usuario confirma el nivel, por lo que la secuencia cambia en cada partida. La función `nuevo_objetivo()` nunca repite el botón anterior:

```c
return (anterior + 1 + (int)(semilla % 3U)) % 4;
```

Al sumar 1, 2 o 3 al botón anterior en módulo 4, el resultado siempre es uno de los otros tres botones.

### 6.5 Control de la LCD por I2C

La LCD 16×2 usa un expansor PCF8574 (dirección `0x27`) y funciona en modo de 4 bits. Cada byte se envía en dos *nibbles*, y cada *nibble* se escribe tres veces por I2C para generar el pulso de habilitación `E`:

| Bit del PCF8574 | Señal de la LCD |
|---|---|
| P0 | RS (0 = comando, 1 = dato) |
| P1 | RW (siempre 0, escritura) |
| P2 | E (habilitación) |
| P3 | Luz de fondo |
| P4–P7 | D4–D7 |

Las escrituras usan la función de bajo nivel `XIic_Send()` del controlador AXI IIC. Si el envío falla (por ejemplo, si la LCD no está conectada), el programa desactiva la LCD y lo informa por la consola serial en lugar de bloquearse.

---

## 7. Pruebas y evidencias

### 7.1 Prueba preliminar en Arduino

Antes de pasar a la FPGA, se probó la lógica de reacción con un solo botón arcade en Arduino.

**Video:** [Prueba con Arduino y un botón](https://drive.google.com/file/d/1WjhOY8R8WuB5cE1FQtvoX4--27GHmQXy/view?usp=sharing)

### 7.2 Prueba de LCD y 6 botones en la FPGA

El programa `sw/pruebas/prueba_lcd_botones.c` verificó por separado la LCD I2C y los seis botones: cada LED sigue a su botón y la LCD muestra cuáles están presionados (por ejemplo, `PULSADOS: 1-3---`).

### 7.3 Modo 1 en la FPGA

Funcionamiento completo del modo 1 en la Zybo Z7-10 con la LCD y los seis botones arcade.

**Video:** [Modo 1 funcionando en la FPGA](https://drive.google.com/file/d/1lOwvtrwdwPgxMpb8wyeLWnznuTO7bBA7/view?usp=sharing)

---

## 8. Trabajo pendiente

| Objetivo | Tarea |
|---|---|
| 1 | Ensamblar la consola e instalar el cableado, los botones, la LCD y el volante |
| 2 | Implementar los modos 2 (lógico) y 3 (manejo) |
| 3 | Calcular y guardar el tiempo de reacción de cada respuesta (instante de la pulsación menos instante en que se encendió el LED), y mostrar el promedio y el mejor tiempo al final de la partida |
| 4 | Leer el encoder, los pedales y los sensores IR, y generar el PWM del servomotor para el indicador de puntaje |
| 5 | Realizar pruebas con usuarios y analizar los tiempos de reacción por nivel |

---

## 9. Estructura del repositorio

```
DRIVEBIT/
├── README.md
├── hw/
│   ├── Entrenador_Reflejos_Final.xsa   # Plataforma de hardware exportada de Vivado (incluye el bitstream)
│   └── reflejos.xdc                    # Asignación de pines
├── sw/
│   ├── main.c                          # Modo 1: botones y LCD
│   └── pruebas/
│       └── prueba_lcd_botones.c        # Prueba de la LCD y los 6 botones
└── imgs/                               # Diseño y fabricación de la consola
```
