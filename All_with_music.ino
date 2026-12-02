
const int lightPin = A0;
const int pitchPotPin = A1;
const int sensitivityPotPin = A2;

const int buzzerPin = 8;
const int buttonPin = 2;

bool soundOn = false;
bool lastButtonState = HIGH;

unsigned long lastPressTime = 0;

// STARTUP SOUND
void startupSound() {
  noTone(buzzerPin);

  tone(buzzerPin, 400);
  delay(150);

  tone(buzzerPin, 600);
  delay(150);

  tone(buzzerPin, 900);
  delay(250);

  noTone(buzzerPin);

  // Pause before theremin begins
  delay(500);
}

// SHUTDOWN SOUND
void shutdownSound() {
  noTone(buzzerPin);

  // Pause before shutdown melody
  delay(500);

  tone(buzzerPin, 900);
  delay(150);

  tone(buzzerPin, 600);
  delay(150);

  tone(buzzerPin, 300);
  delay(300);

  noTone(buzzerPin);
}

// REQUIRED SETUP FUNCTION
void setup() {
  pinMode(buzzerPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);

  Serial.begin(9600);
  Serial.println("Screaming Shadow Ready!");
}

// REQUIRED LOOP FUNCTION
void loop() {
  bool buttonState = digitalRead(buttonPin);

  // Detect ON/OFF button press
  if (lastButtonState == HIGH &&
      buttonState == LOW &&
      millis() - lastPressTime > 200) {

    soundOn = !soundOn;
    lastPressTime = millis();

    if (soundOn) {
      Serial.println("Sound ON");
      startupSound();
    } else {
      Serial.println("Sound OFF");
      shutdownSound();
    }
  }

  lastButtonState = buttonState;

  // THEREMIN SOUND
  if (soundOn) {

    int lightValue = analogRead(lightPin);
    int pitchPotValue = analogRead(pitchPotPin);
    int sensitivityPotValue =
      analogRead(sensitivityPotPin);

    // Pitch knob
    int pitchOffset = map(
      pitchPotValue, 0, 1023, -400, 400
    );

    // Sensitivity knob
    int sensitivity = map(
      sensitivityPotValue, 0, 1023, 0, 100
    );

    // Light sensor effect
    int lightDifference = lightValue - 512;

    long lightEffect =
      (long)lightDifference * sensitivity / 100;

    // Calculate final pitch
    int pitch = 700 + pitchOffset + lightEffect;

    pitch = constrain(pitch, 100, 2000);

    // Play sound
    tone(buzzerPin, pitch);

    // Serial Monitor
    Serial.print("Light: ");
    Serial.print(lightValue);

    Serial.print(" | Pitch: ");
    Serial.print(pitch);

    Serial.print(" | Sensitivity: ");
    Serial.print(sensitivity);
    Serial.println("%");

  } else {
    noTone(buzzerPin);
  }

  delay(10);
}
