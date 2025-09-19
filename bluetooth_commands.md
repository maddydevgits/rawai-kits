# Bluetooth Commands Reference

## Connection Process

1. **Pair with ESP32**:
   - Device Name: `ESP32_MotorControl`
   - Default PIN: None (ESP32 doesn't require PIN)

2. **Authentication**:
   - Default Admin Password: `ADMIN123`
   - Send password to authenticate admin access
   - Password can be changed in the code

## Available Commands

### Speed Control Commands

#### `SPEED:<value>`
- **Purpose**: Set motor speed
- **Range**: 50-255
- **Example**: `SPEED:150`
- **Response**: `Speed set to: 150`

#### `MAXSPEED:<value>`
- **Purpose**: Set maximum allowed speed limit
- **Range**: 50-255
- **Example**: `MAXSPEED:200`
- **Response**: `Maximum speed set to: 200`
- **Note**: Automatically adjusts current speed if it exceeds new limit

### System Control Commands

#### `STATUS`
- **Purpose**: Get complete system status
- **Response**: Detailed status report including:
  - Motor enabled state
  - Alcohol safety status
  - Current speed settings
  - Admin authentication status
  - Real-time alcohol level reading

#### `STOP`
- **Purpose**: Emergency stop motor
- **Response**: `Motor stopped by admin command`
- **Note**: Immediately stops motor regardless of RFID state

#### `RESET`
- **Purpose**: Reset admin session
- **Response**: `Admin session reset`
- **Note**: Requires re-authentication for further commands

## Command Examples

### Basic Speed Control
```
ADMIN123
SPEED:100
STATUS
SPEED:200
```

### Speed Limiting
```
ADMIN123
MAXSPEED:150
SPEED:200
STATUS
```

### Emergency Stop
```
ADMIN123
STOP
STATUS
```

### Session Management
```
ADMIN123
SPEED:120
RESET
ADMIN123
STATUS
```

## Response Messages

### Success Messages
- `Admin authenticated successfully!`
- `Speed set to: <value>`
- `Maximum speed set to: <value>`
- `Motor stopped by admin command`
- `Admin session reset`

### Error Messages
- `Invalid password!`
- `Invalid speed! Range: 50-255`
- `Invalid max speed! Range: 50-255`
- `Unknown command. Available: SPEED:<value>, MAXSPEED:<value>, STATUS, STOP, RESET`
- `Please authenticate first with admin password`

### System Alerts
- `ALERT: Alcohol detected - Motor stopped for safety!`
- `Motor enabled by RFID access`
- `Motor disabled by RFID access`
- `Access denied - Alcohol detected!`
- `Unauthorized access attempt!`

## Status Report Format

When using `STATUS` command, you'll receive:
```
=== SYSTEM STATUS ===
Motor Enabled: YES/NO
Alcohol Safe: YES/NO
Current Speed: <value>
Max Allowed Speed: <value>
Admin Authenticated: YES/NO
Alcohol Level: <analog_reading>
===================
```

## Real-time Monitoring

The system continuously sends:
- Alcohol level readings every 2 seconds
- RFID access notifications
- Motor state changes
- Error conditions

## Security Features

1. **Password Protection**: Admin commands require authentication
2. **Session Timeout**: Admin session can be reset
3. **Access Logging**: All commands and access attempts are logged
4. **Safety Override**: Alcohol detection overrides all motor commands

## Troubleshooting Bluetooth

### Connection Issues
1. Ensure ESP32 is powered on
2. Check if Bluetooth is enabled on your device
3. Look for "ESP32_MotorControl" in available devices
4. Try restarting ESP32 if connection fails

### Command Issues
1. Ensure exact command format (case-sensitive)
2. Authenticate with admin password first
3. Check serial monitor for error messages
4. Verify ESP32 is receiving commands

### Performance Issues
1. Keep device within Bluetooth range (typically 10m)
2. Avoid interference from other Bluetooth devices
3. Check ESP32 power supply stability
4. Monitor serial output for system errors
