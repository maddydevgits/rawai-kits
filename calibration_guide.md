# System Calibration Guide

## Alcohol Sensor (MQ-3) Calibration

### Initial Setup
1. **Warm-up Period**: Allow 24 hours for sensor stabilization
2. **Environment**: Place in clean air environment
3. **Power**: Ensure stable 5V power supply

### Calibration Process

#### Step 1: Baseline Reading
```cpp
// In clean air environment
int cleanAirReading = analogRead(ALCOHOL_SENSOR_PIN);
Serial.println("Clean air reading: " + String(cleanAirReading));
```

#### Step 2: Test with Known Alcohol Source
1. Use 70% isopropyl alcohol or ethanol
2. Place sensor near alcohol source (not touching)
3. Record reading after 30 seconds
4. Remove alcohol source
5. Wait for reading to return to baseline

#### Step 3: Determine Threshold
```cpp
// Calculate threshold (example)
int cleanAir = 200;        // Your clean air reading
int alcoholPresent = 800;  // Your alcohol reading
int threshold = cleanAir + ((alcoholPresent - cleanAir) * 0.3);
```

#### Step 4: Update Code
```cpp
#define ALCOHOL_THRESHOLD  <your_calculated_value>
```

### Calibration Tips
- Test in actual deployment environment
- Consider temperature effects
- Account for sensor aging
- Regular recalibration recommended

## RFID Card Configuration

### Getting Card UIDs

#### Method 1: Serial Monitor
1. Upload code with RFID detection enabled
2. Present card to reader
3. Check serial monitor for UID
4. Copy UID to authorized cards array

#### Method 2: Dedicated UID Reader
```cpp
void readCardUID() {
  if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
    String cardUID = "";
    for (byte i = 0; i < mfrc522.uid.size; i++) {
      cardUID += String(mfrc522.uid.uidByte[i], HEX);
    }
    cardUID.toUpperCase();
    Serial.println("Card UID: " + cardUID);
  }
}
```

### Adding Authorized Cards
```cpp
String authorizedCards[] = {
  "A1B2C3D4",  // Replace with actual UID
  "E5F6G7H8",  // Replace with actual UID
  "I9J0K1L2"   // Replace with actual UID
};
```

## Motor Speed Calibration

### Speed Range Testing
1. Start with minimum speed (50)
2. Gradually increase until motor starts moving
3. Find maximum safe speed for your motor
4. Update speed limits accordingly

### PWM Calibration
```cpp
// Test different PWM values
for (int speed = 50; speed <= 255; speed += 10) {
  analogWrite(ENA_PIN, speed);
  analogWrite(ENB_PIN, speed);
  Serial.println("Speed: " + String(speed));
  delay(2000);
}
```

## System Timing Calibration

### RFID Timeout
```cpp
#define RFID_TIMEOUT 5000  // Adjust based on usage pattern
```

### Alcohol Check Interval
```cpp
// In loop() function
if (millis() - lastAlcoholCheck > 2000) {  // Adjust interval
  checkAlcoholLevel();
  lastAlcoholCheck = millis();
}
```

## Bluetooth Range Testing

### Range Calibration
1. Test maximum reliable range
2. Note signal strength variations
3. Adjust timeout settings if needed
4. Consider environmental factors

### Connection Stability
```cpp
// Add connection monitoring
if (SerialBT.connected()) {
  // Bluetooth connected
} else {
  // Bluetooth disconnected
}
```

## Safety System Testing

### Alcohol Safety Test
1. Simulate alcohol presence
2. Verify motor stops immediately
3. Test recovery when alcohol removed
4. Confirm visual indicators work

### RFID Access Test
1. Test authorized cards
2. Test unauthorized cards
3. Verify timeout behavior
4. Test multiple card switching

### Emergency Stop Test
1. Test Bluetooth STOP command
2. Verify immediate motor shutdown
3. Test system recovery
4. Confirm status reporting

## Performance Optimization

### Motor Control Smoothing
```cpp
// Add gradual speed changes
void setMotorSpeed(int targetSpeed) {
  int currentSpeed = analogRead(ENA_PIN);
  int step = (targetSpeed > currentSpeed) ? 1 : -1;
  
  while (currentSpeed != targetSpeed) {
    currentSpeed += step;
    analogWrite(ENA_PIN, currentSpeed);
    analogWrite(ENB_PIN, currentSpeed);
    delay(10);
  }
}
```

### Memory Optimization
- Monitor RAM usage
- Optimize string operations
- Use PROGMEM for constants
- Minimize global variables

## Troubleshooting Calibration Issues

### Alcohol Sensor Problems
- **Inconsistent readings**: Check power supply stability
- **False positives**: Increase threshold value
- **No response**: Verify sensor connections
- **Drift over time**: Recalibrate regularly

### RFID Issues
- **Cards not detected**: Check antenna positioning
- **Intermittent detection**: Verify power supply
- **Wrong UIDs**: Double-check card reading
- **Range problems**: Adjust antenna or power

### Motor Control Issues
- **Motor not starting**: Check minimum speed threshold
- **Speed not changing**: Verify PWM connections
- **Direction problems**: Check IN1-IN4 connections
- **Overheating**: Reduce maximum speed or add cooling

## Maintenance Schedule

### Daily Checks
- Visual inspection of all connections
- Test RFID card detection
- Verify alcohol sensor readings
- Check LED indicators

### Weekly Checks
- Full system functionality test
- Bluetooth connection test
- Motor performance check
- Safety system verification

### Monthly Checks
- Alcohol sensor recalibration
- RFID card UID verification
- Power supply voltage check
- Connection integrity test

### Quarterly Checks
- Complete system overhaul
- Component replacement if needed
- Software updates
- Documentation updates
