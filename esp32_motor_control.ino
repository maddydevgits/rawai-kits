/*
 * ESP32 Motor Control System with RFID Access and Bluetooth Speed Control
 * 
 * Features:
 * - RFID access control for motor activation
 * - Alcohol sensor safety check
 * - Bluetooth speed control (admin only)
 * - L298 motor driver control
 * - Safety interlocks and error handling
 * 
 * Hardware Connections:
 * ESP32 -> RC522 RFID Module:
 *   GPIO 21 -> SDA
 *   GPIO 22 -> SCK
 *   GPIO 23 -> MOSI
 *   GPIO 19 -> MISO
 *   GPIO 18 -> RST
 *   GPIO 5  -> SS
 * 
 * ESP32 -> L298 Motor Driver:
 *   GPIO 26 -> ENA (PWM for speed control)
 *   GPIO 27 -> IN1
 *   GPIO 14 -> IN2
 *   GPIO 12 -> IN3
 *   GPIO 13 -> IN4
 *   GPIO 25 -> ENB (PWM for speed control)
 * 
 * ESP32 -> Alcohol Sensor (MQ-3):
 *   GPIO 34 -> Analog input (ADC)
 * 
 * ESP32 -> Status LEDs:
 *   GPIO 2  -> Access LED (Green)
 *   GPIO 4  -> Error LED (Red)
 *   GPIO 15 -> Motor Running LED (Blue)
 */

 #include <SPI.h>
 #include <MFRC522.h>
 #include <BluetoothSerial.h>
 #include <WiFi.h>
 
 // RFID Module pins
 #define SS_PIN    21
 #define RST_PIN   22
 
 // Motor Driver pins
 #define ENA_PIN   26
 #define IN1_PIN   27
 #define IN2_PIN   14
 #define IN3_PIN   12
 #define IN4_PIN   13
 #define ENB_PIN   25
 
 // Alcohol Sensor pin
 #define ALCOHOL_SENSOR_PIN 34
 
 // Status LED pins
 #define ACCESS_LED_PIN     2
 #define ERROR_LED_PIN      4
 #define MOTOR_LED_PIN      15
 
 // System parameters
 #define MAX_SPEED          255
 #define MIN_SPEED          50
 #define ALCOHOL_THRESHOLD  500  // Adjust based on sensor calibration
 #define RFID_TIMEOUT       5000 // 5 seconds timeout for RFID access
 
 // Bluetooth Serial object
 BluetoothSerial SerialBT;
 
 // RFID object
 MFRC522 mfrc522(SS_PIN, RST_PIN);
 
 // System state variables
 bool motorEnabled = false;
 bool adminAuthenticated = false;
 bool alcoholSafe = true;
 int currentSpeed = MIN_SPEED;
 int maxAllowedSpeed = MAX_SPEED;
 unsigned long lastRFIDTime = 0;
 unsigned long lastAlcoholCheck = 0;
 
 // Authorized RFID cards (replace with your actual card UIDs)
 String authorizedCards[] = {
   "F4FD864",  // Replace with actual RFID card UID
   "FCD6F5",  // Replace with actual RFID card UID
   "I9J0K1L2"   // Replace with actual RFID card UID
 };
 
 // Admin Bluetooth commands
 String adminPassword = "ADMIN123"; // Change this password
 bool passwordEntered = false;
 
 void setup() {
   Serial.begin(115200);
   
   // Initialize Bluetooth
   SerialBT.begin("ESP32_MotorControl");
   Serial.println("Bluetooth device is now discoverable as 'ESP32_MotorControl'");
   
   // Initialize SPI and RFID
   SPI.begin();
   mfrc522.PCD_Init();
   
   // Initialize motor driver pins
   pinMode(ENA_PIN, OUTPUT);
   pinMode(IN1_PIN, OUTPUT);
   pinMode(IN2_PIN, OUTPUT);
   pinMode(IN3_PIN, OUTPUT);
   pinMode(IN4_PIN, OUTPUT);
   pinMode(ENB_PIN, OUTPUT);
   
   // Initialize LED pins
   pinMode(ACCESS_LED_PIN, OUTPUT);
   pinMode(ERROR_LED_PIN, OUTPUT);
   pinMode(MOTOR_LED_PIN, OUTPUT);
   
   // Initialize alcohol sensor pin
   pinMode(ALCOHOL_SENSOR_PIN, INPUT);
   
   // Set initial motor state (stopped)
   stopMotor();
   
   // Turn off all LEDs initially
   digitalWrite(ACCESS_LED_PIN, LOW);
   digitalWrite(ERROR_LED_PIN, LOW);
   digitalWrite(MOTOR_LED_PIN, LOW);
   
   Serial.println("ESP32 Motor Control System Initialized");
   Serial.println("Waiting for RFID card or Bluetooth connection...");
   
   // Perform initial alcohol check
   checkAlcoholLevel();
 }
 
 void loop() {
   // Check alcohol level every 2 seconds
   if (millis() - lastAlcoholCheck > 2000) {
     checkAlcoholLevel();
     lastAlcoholCheck = millis();
   }
   
   // Handle Bluetooth communication
   handleBluetoothCommands();
   
   // Handle RFID card detection
   handleRFIDAccess();
   
   // Update motor control
   updateMotorControl();
   
   // Update status LEDs
   updateStatusLEDs();
   
   // Check for RFID timeout
   // if (motorEnabled && millis() - lastRFIDTime > RFID_TIMEOUT) {
   //   motorEnabled = false;
   //   stopMotor();
   //   Serial.println("RFID access timeout - Motor stopped");
   // }
   
   delay(100);
 }
 
 void checkAlcoholLevel() {
   int alcoholValue = analogRead(ALCOHOL_SENSOR_PIN);
   
   // Check if alcohol level is safe
   if (alcoholValue > ALCOHOL_THRESHOLD) {
     alcoholSafe = false;
     if (motorEnabled) {
       motorEnabled = false;
       stopMotor();
       Serial.println("ALCOHOL DETECTED - Motor stopped for safety!");
       SerialBT.println("ALERT: Alcohol detected - Motor stopped for safety!");
     }
   } else {
     alcoholSafe = true;
   }
   
   // Send alcohol level to Bluetooth
   if (SerialBT.connected()) {
     SerialBT.print("Alcohol Level: ");
     SerialBT.print(alcoholValue);
     SerialBT.print(" (Safe: ");
     SerialBT.print(alcoholSafe ? "YES" : "NO");
     SerialBT.println(")");
   }
 }
 
 void handleBluetoothCommands() {
   if (SerialBT.available()) {
     String command = SerialBT.readString();
     command.trim();
     
     Serial.println("Bluetooth command received: " + command);
     
     // Check for admin password
     if (!passwordEntered) {
       if (command == adminPassword) {
         adminAuthenticated = true;
         passwordEntered = true;
         SerialBT.println("Admin authenticated successfully!");
         SerialBT.println("Available commands:");
         SerialBT.println("SPEED:<value> - Set motor speed (50-255)");
         SerialBT.println("MAXSPEED:<value> - Set maximum allowed speed");
         SerialBT.println("STATUS - Get system status");
         SerialBT.println("STOP - Emergency stop motor");
         SerialBT.println("RESET - Reset admin session");
         Serial.println("Admin authenticated via Bluetooth");
       } else {
         SerialBT.println("Invalid password!");
         Serial.println("Invalid admin password attempt");
       }
       return;
     }
     
     // Admin commands
     if (adminAuthenticated) {
       if (command.startsWith("SPEED:")) {
         int newSpeed = command.substring(6).toInt();
         if (newSpeed >= MIN_SPEED && newSpeed <= maxAllowedSpeed) {
           currentSpeed = newSpeed;
           SerialBT.println("Speed set to: " + String(currentSpeed));
           Serial.println("Motor speed changed to: " + String(currentSpeed));
         } else {
           SerialBT.println("Invalid speed! Range: " + String(MIN_SPEED) + "-" + String(maxAllowedSpeed));
         }
       }
       else if (command.startsWith("MAXSPEED:")) {
         int newMaxSpeed = command.substring(9).toInt();
         if (newMaxSpeed >= MIN_SPEED && newMaxSpeed <= MAX_SPEED) {
           maxAllowedSpeed = newMaxSpeed;
           if (currentSpeed > maxAllowedSpeed) {
             currentSpeed = maxAllowedSpeed;
           }
           SerialBT.println("Maximum speed set to: " + String(maxAllowedSpeed));
           Serial.println("Maximum speed changed to: " + String(maxAllowedSpeed));
         } else {
           SerialBT.println("Invalid max speed! Range: " + String(MIN_SPEED) + "-" + String(MAX_SPEED));
         }
       }
       else if (command == "STATUS") {
         sendSystemStatus();
       }
       else if (command == "STOP") {
         motorEnabled = false;
         stopMotor();
         SerialBT.println("Motor stopped by admin command");
         Serial.println("Motor stopped by admin command");
       }
       else if (command == "RESET") {
         adminAuthenticated = false;
         passwordEntered = false;
         SerialBT.println("Admin session reset");
         Serial.println("Admin session reset");
       }
       else {
         SerialBT.println("Unknown command. Available: SPEED:<value>, MAXSPEED:<value>, STATUS, STOP, RESET");
       }
     } else {
       SerialBT.println("Please authenticate first with admin password");
     }
   }
 }
 
 void handleRFIDAccess() {
   // Look for new cards
   if (!mfrc522.PICC_IsNewCardPresent()) {
     return;
   }
   
   // Select one of the cards
   if (!mfrc522.PICC_ReadCardSerial()) {
     return;
   }
   
   // Get card UID
   String cardUID = "";
   for (byte i = 0; i < mfrc522.uid.size; i++) {
     cardUID += String(mfrc522.uid.uidByte[i], HEX);
   }
   cardUID.toUpperCase();
   
   Serial.println("RFID Card detected: " + cardUID);
   
   // Check if card is authorized
   bool isAuthorized = false;
   for (int i = 0; i < sizeof(authorizedCards) / sizeof(authorizedCards[0]); i++) {
     if (cardUID == authorizedCards[i]) {
       isAuthorized = true;
       break;
     }
   }
   
   if (isAuthorized) {
     if (alcoholSafe) {
       motorEnabled = !motorEnabled; // Toggle motor state
       lastRFIDTime = millis();
       
       if (motorEnabled) {
         Serial.println("Authorized access - Motor enabled");
         SerialBT.println("Motor enabled by RFID access");
       } else {
         stopMotor();
         Serial.println("Authorized access - Motor disabled");
         SerialBT.println("Motor disabled by RFID access");
       }
     } else {
       Serial.println("Authorized card but alcohol detected - Access denied");
       SerialBT.println("Access denied - Alcohol detected!");
     }
   } else {
     Serial.println("Unauthorized RFID card: " + cardUID);
     SerialBT.println("Unauthorized access attempt!");
   }
   
   // Halt PICC
   mfrc522.PICC_HaltA();
   // Stop encryption on PCD
   mfrc522.PCD_StopCrypto1();
 }
 
 void updateMotorControl() {
   if (motorEnabled && alcoholSafe) {
     // Set motor direction (forward)
     digitalWrite(IN1_PIN, HIGH);
     digitalWrite(IN2_PIN, LOW);
     digitalWrite(IN3_PIN, HIGH);
     digitalWrite(IN4_PIN, LOW);
     
     // Set motor speed
     analogWrite(ENA_PIN, currentSpeed);
     analogWrite(ENB_PIN, currentSpeed);
   } else {
     stopMotor();
   }
 }
 
 void stopMotor() {
   digitalWrite(IN1_PIN, LOW);
   digitalWrite(IN2_PIN, LOW);
   digitalWrite(IN3_PIN, LOW);
   digitalWrite(IN4_PIN, LOW);
   analogWrite(ENA_PIN, 0);
   analogWrite(ENB_PIN, 0);
 }
 
 void updateStatusLEDs() {
   // Access LED (Green) - Blink when RFID access granted
   if (motorEnabled && alcoholSafe) {
     digitalWrite(ACCESS_LED_PIN, (millis() / 500) % 2);
   } else {
     digitalWrite(ACCESS_LED_PIN, LOW);
   }
   
   // Error LED (Red) - On when alcohol detected or unauthorized access
   digitalWrite(ERROR_LED_PIN, !alcoholSafe);
   
   // Motor Running LED (Blue) - On when motor is running
   digitalWrite(MOTOR_LED_PIN, motorEnabled && alcoholSafe);
 }
 
 void sendSystemStatus() {
   SerialBT.println("=== SYSTEM STATUS ===");
   SerialBT.println("Motor Enabled: " + String(motorEnabled ? "YES" : "NO"));
   SerialBT.println("Alcohol Safe: " + String(alcoholSafe ? "YES" : "NO"));
   SerialBT.println("Current Speed: " + String(currentSpeed));
   SerialBT.println("Max Allowed Speed: " + String(maxAllowedSpeed));
   SerialBT.println("Admin Authenticated: " + String(adminAuthenticated ? "YES" : "NO"));
   SerialBT.println("Alcohol Level: " + String(analogRead(ALCOHOL_SENSOR_PIN)));
   SerialBT.println("===================");
 }
 