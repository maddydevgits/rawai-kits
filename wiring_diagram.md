# ESP32 Motor Control System - Wiring Diagram

## Hardware Components Required

1. **ESP32 Development Board**
2. **RC522 RFID Module**
3. **MQ-3 Alcohol Sensor**
4. **L298N Motor Driver Module**
5. **DC Motor (12V recommended)**
6. **LEDs (Red, Green, Blue)**
7. **Resistors (220Ω for LEDs)**
8. **Jumper Wires**
9. **Breadboard or PCB**
10. **Power Supply (12V for motor, 5V for ESP32)**

## Pin Connections

### ESP32 to RC522 RFID Module
```
ESP32 Pin    →    RC522 Pin
GPIO 21      →    SDA
GPIO 22      →    SCK  
GPIO 23      →    MOSI
GPIO 19      →    MISO
GPIO 18      →    RST
GPIO 5       →    SS
3.3V         →    VCC
GND          →    GND
```

### ESP32 to L298N Motor Driver
```
ESP32 Pin    →    L298N Pin
GPIO 26      →    ENA (PWM)
GPIO 27      →    IN1
GPIO 14      →    IN2
GPIO 12      →    IN3
GPIO 13      →    IN4
GPIO 25      →    ENB (PWM)
GND          →    GND
```

### Motor Connections to L298N
```
Motor Wire 1 →    OUT1 (L298N)
Motor Wire 2 →    OUT2 (L298N)
Motor Wire 3 →    OUT3 (L298N)
Motor Wire 4 →    OUT4 (L298N)
```

### ESP32 to MQ-3 Alcohol Sensor
```
ESP32 Pin    →    MQ-3 Pin
GPIO 34      →    A0 (Analog Output)
5V           →    VCC
GND          →    GND
```

### ESP32 to Status LEDs
```
ESP32 Pin    →    LED    →    Resistor (220Ω)    →    GND
GPIO 2       →    Green  →    220Ω               →    GND
GPIO 4       →    Red    →    220Ω               →    GND
GPIO 15      →    Blue   →    220Ω               →    GND
```

## Power Supply Connections

### L298N Motor Driver Power
- **VCC**: Connect to 12V power supply positive
- **GND**: Connect to 12V power supply negative and ESP32 GND
- **5V**: Connect to ESP32 5V (if available) or use voltage regulator

### ESP32 Power
- **VIN**: Connect to 5V power supply
- **GND**: Connect to power supply ground

## Circuit Diagram Notes

1. **Common Ground**: Ensure all components share the same ground reference
2. **Power Isolation**: Keep motor power (12V) separate from logic power (5V/3.3V)
3. **Pull-up Resistors**: RC522 module may need pull-up resistors on SPI lines
4. **Motor Protection**: Consider adding flyback diodes across motor terminals
5. **Alcohol Sensor Calibration**: MQ-3 sensor needs 24-hour warm-up period

## Safety Considerations

1. **Alcohol Sensor**: Place sensor in well-ventilated area
2. **Motor Safety**: Ensure motor is securely mounted
3. **Power Supply**: Use appropriate fuse protection
4. **Heat Dissipation**: L298N may need heat sink for high current applications
5. **RFID Range**: Keep metal objects away from RFID antenna

## Troubleshooting

### Common Issues:
1. **RFID Not Working**: Check SPI connections and power supply
2. **Motor Not Moving**: Verify L298N power supply and enable pins
3. **Bluetooth Not Connecting**: Ensure ESP32 Bluetooth is enabled
4. **Alcohol Sensor False Readings**: Allow proper warm-up time and calibrate threshold

### Testing Steps:
1. Upload code to ESP32
2. Check serial monitor for initialization messages
3. Test RFID card detection
4. Test Bluetooth connection
5. Test motor control
6. Test alcohol sensor readings
