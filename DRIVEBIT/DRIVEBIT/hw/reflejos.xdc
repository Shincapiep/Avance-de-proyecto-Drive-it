
# ==========================================
# ENTRENADOR DE REFLEJOS - ZYBO Z7-10
# 6 BOTONES ARCADE Y 6 LEDS
# VIVADO 2025.2
# ==========================================

# ==========================================
# PMOD JE - BOTONES 1 A 4
# ==========================================

# LED 1 - FACIL - JE1
set_property PACKAGE_PIN V12 [get_ports {leds_12V_tri_o[0]}]
set_property IOSTANDARD LVCMOS33 [get_ports {leds_12V_tri_o[0]}]

# BOTON 1 - FACIL - JE2
set_property PACKAGE_PIN W16 [get_ports {botones_n_tri_i[0]}]
set_property IOSTANDARD LVCMOS33 [get_ports {botones_n_tri_i[0]}]
set_property PULLUP true [get_ports {botones_n_tri_i[0]}]

# LED 2 - INTERMEDIO - JE3
set_property PACKAGE_PIN J15 [get_ports {leds_12V_tri_o[1]}]
set_property IOSTANDARD LVCMOS33 [get_ports {leds_12V_tri_o[1]}]

# BOTON 2 - INTERMEDIO - JE4
set_property PACKAGE_PIN H15 [get_ports {botones_n_tri_i[1]}]
set_property IOSTANDARD LVCMOS33 [get_ports {botones_n_tri_i[1]}]
set_property PULLUP true [get_ports {botones_n_tri_i[1]}]

# LED 3 - DIFICIL - JE7
set_property PACKAGE_PIN V13 [get_ports {leds_12V_tri_o[2]}]
set_property IOSTANDARD LVCMOS33 [get_ports {leds_12V_tri_o[2]}]

# BOTON 3 - DIFICIL - JE8
set_property PACKAGE_PIN U17 [get_ports {botones_n_tri_i[2]}]
set_property IOSTANDARD LVCMOS33 [get_ports {botones_n_tri_i[2]}]
set_property PULLUP true [get_ports {botones_n_tri_i[2]}]

# LED 4 - MUY DIFICIL - JE9
set_property PACKAGE_PIN T17 [get_ports {leds_12V_tri_o[3]}]
set_property IOSTANDARD LVCMOS33 [get_ports {leds_12V_tri_o[3]}]

# BOTON 4 - MUY DIFICIL - JE10
set_property PACKAGE_PIN Y17 [get_ports {botones_n_tri_i[3]}]
set_property IOSTANDARD LVCMOS33 [get_ports {botones_n_tri_i[3]}]
set_property PULLUP true [get_ports {botones_n_tri_i[3]}]


# ==========================================
# PMOD JC - BOTONES 5 Y 6
# ==========================================

# BOTON 5 - AZUL / REINICIO - JC1
set_property PACKAGE_PIN V15 [get_ports {botones_n_tri_i[4]}]
set_property IOSTANDARD LVCMOS33 [get_ports {botones_n_tri_i[4]}]
set_property PULLUP true [get_ports {botones_n_tri_i[4]}]

# LED 5 - AZUL - JC2
set_property PACKAGE_PIN W15 [get_ports {leds_12V_tri_o[4]}]
set_property IOSTANDARD LVCMOS33 [get_ports {leds_12V_tri_o[4]}]

# BOTON 6 - JC3
set_property PACKAGE_PIN T11 [get_ports {botones_n_tri_i[5]}]
set_property IOSTANDARD LVCMOS33 [get_ports {botones_n_tri_i[5]}]
set_property PULLUP true [get_ports {botones_n_tri_i[5]}]

# LED 6 - JC4
set_property PACKAGE_PIN T10 [get_ports {leds_12V_tri_o[5]}]
set_property IOSTANDARD LVCMOS33 [get_ports {leds_12V_tri_o[5]}]

# ==========================================

# ==========================================
# AXI GPIO 1 - SENSORES INFRARROJOS
# ==========================================

# SENSOR IR 1 - JC7
set_property -dict {PACKAGE_PIN W14 IOSTANDARD LVCMOS33} [get_ports {sensores_ir_tri_i[0]}]

# SENSOR IR 2 - JC8
set_property -dict {PACKAGE_PIN Y14 IOSTANDARD LVCMOS33} [get_ports {sensores_ir_tri_i[1]}]

# SENSOR IR 3 - JC9
set_property -dict {PACKAGE_PIN T12 IOSTANDARD LVCMOS33} [get_ports {sensores_ir_tri_i[2]}]

# SENSOR IR 4 - JC10
set_property -dict {PACKAGE_PIN U12 IOSTANDARD LVCMOS33} [get_ports {sensores_ir_tri_i[3]}]


# ==========================================
# AXI GPIO 1 - PEDALES
# ==========================================

# PEDAL 1 - JD1
set_property -dict {PACKAGE_PIN T14 IOSTANDARD LVCMOS33 PULLUP true} [get_ports {pedales_n_tri_i[0]}]

# PEDAL 2 - JD2
set_property -dict {PACKAGE_PIN T15 IOSTANDARD LVCMOS33 PULLUP true} [get_ports {pedales_n_tri_i[1]}]


# ==========================================
# AXI GPIO 2 - ENCODER ROTATIVO KY-040
# ZYBO Z7-10 - PMOD JD
# ==========================================

# ENCODER CLK - JD3
set_property PACKAGE_PIN P14 [get_ports {encoder_tri_i[0]}]
set_property IOSTANDARD LVCMOS33 [get_ports {encoder_tri_i[0]}]
set_property PULLUP true [get_ports {encoder_tri_i[0]}]

# ENCODER DT - JD4
set_property PACKAGE_PIN R14 [get_ports {encoder_tri_i[1]}]
set_property IOSTANDARD LVCMOS33 [get_ports {encoder_tri_i[1]}]
set_property PULLUP true [get_ports {encoder_tri_i[1]}]

# ENCODER SW - JD7
set_property PACKAGE_PIN U14 [get_ports {encoder_tri_i[2]}]
set_property IOSTANDARD LVCMOS33 [get_ports {encoder_tri_i[2]}]
set_property PULLUP true [get_ports {encoder_tri_i[2]}]


# ==========================================
# AXI IIC - LCD 16x2 CON PCF8574
# ZYBO Z7-10 - PMOD JD
# ==========================================

# SDA - JD9
set_property PACKAGE_PIN V17 [get_ports {lcd_i2c_sda_io}]
set_property IOSTANDARD LVCMOS33 [get_ports {lcd_i2c_sda_io}]

# SCL - JD10
set_property PACKAGE_PIN V18 [get_ports {lcd_i2c_scl_io}]
set_property IOSTANDARD LVCMOS33 [get_ports {lcd_i2c_scl_io}]


# ==========================================
# AXI TIMER - SERVOMOTOR SG90
# ZYBO Z7-10 - PMOD JD8
# ==========================================

set_property PACKAGE_PIN U15 [get_ports {servo_pwm}]
set_property IOSTANDARD LVCMOS33 [get_ports {servo_pwm}]
