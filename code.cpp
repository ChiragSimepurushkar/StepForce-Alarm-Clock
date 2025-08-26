//****Run this on Arduino IDE****//

#define FORCE_PIN 33        // GPIO33 for Force Sensor
#define RELAY_PIN 5         // GPIO5 for Relay Control (Alarm)
#define BUZZER_PIN 12       // GPIO12 for Buzzer
#define GREEN_LED_PIN 2     // GPIO2 for Green LED Indicator
#define RED_LED_PIN 13      // GPIO13 for Red LED Indicator
#define RGB_LED_PIN 15      // GPIO15 for RGB LED

#define FORCE_THRESHOLD 100 // Minimum force required to register a press
#define GAME_ATTEMPTS 10    // Total game rounds
#define WIN_THRESHOLD 5     // Minimum wins required to stop the alarm
#define PENALTY_TIME 60000  // 1-minute penalty for cheating

int wins = 0, attempts = 0;
bool gameActive = true;
unsigned long lastBuzzerTime = 0;

void setup() {
  Serial.begin(9600);
  
  pinMode(RELAY_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(RGB_LED_PIN, OUTPUT);
  
  digitalWrite(RELAY_PIN, LOW);   // Alarm initially OFF
  digitalWrite(BUZZER_PIN, LOW);  // Buzzer OFF
  digitalWrite(GREEN_LED_PIN, LOW); // Green LED OFF
  digitalWrite(RED_LED_PIN, LOW);   // Red LED OFF
  digitalWrite(RGB_LED_PIN, LOW);   // RGB LED OFF

  playStartGameSound();
}

void loop() {
  if (!gameActive) {
    if (millis() - lastBuzzerTime >= PENALTY_TIME) {
      Serial.println("Game Restarting...");
      blinkRedLED(100, 100, 10); // Blink Red LED before restarting
      playStartGameSound();
      gameActive = true;
      attempts = 0;
      wins = 0;
    }
    return;  // Wait until penalty time is over
  }

  if (attempts < GAME_ATTEMPTS) {
    delay(random(2000, 6000)); // Random delay before Green LED turns on
    digitalWrite(GREEN_LED_PIN, HIGH); // Turn Green LED ON
    Serial.println("PRESS FSR NOW!");

    unsigned long startTime = millis();
    bool success = false;

    while (millis() - startTime < 1000) { // 1-second reaction time
      int pressure = analogRead(FORCE_PIN);
      Serial.print("Pressure: ");
      Serial.println(pressure);

      if (pressure > FORCE_THRESHOLD) {
        success = true;
        break;
      }
      delay(50); // Small delay to stabilize readings
    }

    digitalWrite(GREEN_LED_PIN, LOW); // Turn Green LED OFF
    delay(2000); // Wait 2 seconds before checking for cheating

    // Check if the user is still applying pressure (cheating)
    if (analogRead(FORCE_PIN) > FORCE_THRESHOLD) {
      Serial.println("CHEATING DETECTED! 1-Minute Penalty Applied.");
      digitalWrite(RELAY_PIN, LOW); // Activate alarm
      blinkRedLED(500, 500, 5); // Blink Red LED rapidly for 5 seconds
      playCheatGameSound();

      lastBuzzerTime = millis();
      gameActive = false; // Enter penalty mode
      return;
    }

    if (success) {
      wins++;
      Serial.println("Success!");
      blinkRGBLED(500, 500, 1); 
      
    } else {
      Serial.println("Failed!");
      blinkRedLED(500, 500, 1); // Blink Red LED once on failure
    }

    attempts++;

    if (wins >= WIN_THRESHOLD) {
      Serial.println("GAME WON! Turning Alarm OFF.");
        pinMode(RELAY_PIN, OUTPUT);
      digitalWrite(RELAY_PIN, HIGH); // Alarm OFF
      digitalWrite(RGB_LED_PIN, HIGH); // Turn RGB LED ON for 10 seconds
      playWinGameSound();
      delay(10000);
      digitalWrite(RGB_LED_PIN, LOW); // Turn RGB LED OFF
      gameActive = false;
      return;
    }
  } else {
    Serial.println("GAME LOST! Penalty Time Activated!");
    digitalWrite(RELAY_PIN, LOW); // Alarm ON
    digitalWrite(RED_LED_PIN, HIGH); // Turn Red LED ON for 10 seconds
    playLoseGameSound();
    delay(10000);
    digitalWrite(RED_LED_PIN, LOW); // Turn Red LED OFF

    lastBuzzerTime = millis();
    gameActive = false; // Enter penalty mode
  }
}

// Function to blink the Red LED
void blinkRedLED(int onTime, int offTime, int repeat) {
  for (int i = 0; i < repeat; i++) {
    digitalWrite(RED_LED_PIN, HIGH);
    delay(onTime);
    digitalWrite(RED_LED_PIN, LOW);
    delay(offTime);
  }
}

void blinkRGBLED(int onTime, int offTime, int repeat) {
  for (int i = 0; i < repeat; i++) {
    digitalWrite(RGB_LED_PIN, HIGH);
    delay(onTime);
    digitalWrite(RGB_LED_PIN, LOW);
    delay(offTime);
  }
}

// Function to play a short beep
void shortBeep(int frequency, int duration) {
  tone(BUZZER_PIN, frequency, duration);
  delay(duration);
  noTone(BUZZER_PIN);
  delay(50); // Short pause between beeps
}

// Function to play the start game sound
void playStartGameSound() {
  for (int i = 0; i < 5; i++) { // Repeat 5 times
    shortBeep(1000, 100); // 1 kHz beep for 100 ms
  }
  delay(3000); // 3-second pause
}

// Function to play the lose game sound
void playLoseGameSound() {
  for (int i = 0; i < 10; i++) { // Repeat 10 times
    shortBeep(500, 200); // 500 Hz beep for 200 ms
    shortBeep(500, 200); // 500 Hz beep for 200 ms
    delay(200); // Pause between pairs
  }
  delay(3000);
}

// Function to play the win game sound
void playWinGameSound() {
  for (int i = 0; i < 6; i++) { // Repeat 6 times
    shortBeep(1500, 300); // 1.5 kHz beep for 300 ms
    delay(100); // Short pause
    shortBeep(1500, 300); // 1.5 kHz beep for 300 ms
    delay(100); // Short pause
    shortBeep(1500, 300); // 1.5 kHz beep for 300 ms
    delay(500); // Longer pause between sets
  }
  delay(3000);
}

// Function to play the cheat game sound
void playCheatGameSound() {
  for (int i = 0; i < 10; i++) { // Repeat 10 times
    shortBeep(800, 150);  // 800 Hz beep for 150 ms
    shortBeep(1200, 150); // 1200 Hz beep for 150 ms
    delay(100);           // Short pause between beeps
  }
}
