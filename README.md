# ESP32 Motor Control System with RFID Access and Bluetooth Speed Control

A comprehensive ESP32-based motor control system that integrates RFID access control, alcohol sensor monitoring, and Bluetooth-based speed management for enhanced safety and security.

## Features

### 🔐 RFID Access Control
- Authorized RFID card detection
- Motor activation/deactivation through RFID
- Multiple authorized cards support
- Access timeout protection

### 🍺 Alcohol Safety Monitoring
- MQ-3 alcohol sensor integration
- Real-time alcohol level monitoring
- Automatic motor shutdown when alcohol detected
- Safety-first approach

### 📱 Bluetooth Speed Control
- Admin authentication system
- Remote speed adjustment (50-255 range)
- Maximum speed limiting
- Real-time system status monitoring
- Emergency stop functionality

### ⚡ Motor Control
- L298N motor driver integration
- PWM-based speed control
- Bidirectional motor control capability
- Smooth acceleration/deceleration

### 🚨 Safety Features
- Multiple safety interlocks
- Visual status indicators (LEDs)
- Comprehensive error handling
- Alcohol-based access restriction

## Hardware Requirements

- ESP32 Development Board
- RC522 RFID Module
- MQ-3 Alcohol Sensor
- L298N Motor Driver Module
- DC Motor (12V recommended)
- Status LEDs (Red, Green, Blue)
- Resistors (220Ω)
- Power Supply (12V for motor, 5V for ESP32)
- Jumper wires and breadboard

## Installation

1. **Install Required Libraries**:
   - MFRC522 Library (Miguel Balboa)
   - ESP32 Arduino Core (if not already installed)

2. **Hardware Setup**:
   - Follow the wiring diagram in `wiring_diagram.md`
   - Ensure proper power supply connections
   - Connect all components as per pin assignments

3. **Code Configuration**:
   - Update RFID card UIDs in the `authorizedCards[]` array
   - Modify `adminPassword` for Bluetooth authentication
   - Adjust `ALCOHOL_THRESHOLD` based on sensor calibration

4. **Upload Code**:
   - Select ESP32 Dev Module board
   - Choose appropriate COM port
   - Upload the sketch to ESP32

## Usage

### RFID Access Control
1. Present authorized RFID card to the reader
2. System checks alcohol level
3. If safe, motor activates/deactivates
4. Access LED indicates status

### Bluetooth Speed Control
1. Connect to "ESP32_MotorControl" Bluetooth device
2. Enter admin password: `ADMIN123` (default)
3. Use available commands:
   - `SPEED:<value>` - Set motor speed (50-255)
   - `MAXSPEED:<value>` - Set maximum allowed speed
   - `STATUS` - Get system status
   - `STOP` - Emergency stop motor
   - `RESET` - Reset admin session

### Safety Features
- Motor automatically stops if alcohol is detected
- RFID access timeout (5 seconds)
- Visual indicators for all system states
- Emergency stop via Bluetooth

## System Status Indicators

### LEDs
- **Green LED**: Access granted (blinking when motor active)
- **Red LED**: Error state (alcohol detected or unauthorized access)
- **Blue LED**: Motor running

### Serial Monitor
- Real-time system status
- RFID card detection logs
- Bluetooth command logs
- Alcohol level readings

## Configuration

### RFID Cards
Replace the example UIDs in `authorizedCards[]` with your actual RFID card UIDs:
```cpp
String authorizedCards[] = {
  "YOUR_CARD_UID_1",
  "YOUR_CARD_UID_2",
  "YOUR_CARD_UID_3"
};
```

### Admin Password
Change the default admin password:
```cpp
String adminPassword = "YOUR_SECURE_PASSWORD";
```

### Alcohol Threshold
Adjust based on your sensor calibration:
```cpp
#define ALCOHOL_THRESHOLD  500  // Modify this value
```

## Safety Warnings

⚠️ **Important Safety Notes**:
- This system is designed for educational and controlled environments
- Always ensure proper motor mounting and safety guards
- Test alcohol sensor calibration before deployment
- Use appropriate power supply protection
- Keep RFID cards secure and limit access

## Troubleshooting

### Common Issues
1. **RFID not detected**: Check SPI connections and power
2. **Motor not moving**: Verify L298N power supply and connections
3. **Bluetooth connection failed**: Ensure ESP32 Bluetooth is enabled
4. **False alcohol readings**: Allow 24-hour sensor warm-up period

### Debug Steps
1. Check serial monitor for error messages
2. Verify all connections per wiring diagram
3. Test individual components separately
4. Ensure proper power supply voltages

## License

This project is open source and available under the MIT License.

## Contributing

Contributions are welcome! Please feel free to submit issues, feature requests, or pull requests.

## Support

For technical support or questions, please refer to the troubleshooting section or create an issue in the project repository.
