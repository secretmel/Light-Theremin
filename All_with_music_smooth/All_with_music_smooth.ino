
const int lightPin = A0;
const int pitchPotPin = A1;
const int sensitivityPotPin = A2;

const int buzzerPin = 8;
const int buttonPin = 2;

bool soundOn = false;
bool lastButtonState = HIGH;
bool firstReading = true;

unsigned long lastPressTime = 0;
unsigned long lastSerialTime = 0;

// SMOOTHING VARIABLES
float smoothLight = 0;
float smoothPitchPot = 0;
float smoothSensitivityPot = 0;
float smoothFrequency = 700;

int lastFrequency = 0;

// SMOOTHING SETTINGS
const float lightSmoothing = 0.15;
const float potSmoothing = 0.10;
const float frequencySmoothing = 0.12;

const int frequencyDeadband = 2;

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
  delay(500);
}

// SHUTDOWN SOUND
void shutdownSound() {
  noTone(buzzerPin);

  delay(500);

  tone(buzzerPin, 900);
  delay(150);

  tone(buzzerPin, 600);
  delay(150);

  tone(buzzerPin, 300);
  delay(300);

  noTone(buzzerPin);
}

// SYSTEM INITIALIZATION
void setup() {
  pinMode(buzzerPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);

  Serial.begin(9600);
  Serial.println("Screaming Shadow Ready!");
}

// MAIN PROGRAM LOOP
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

      // Reset smoothing when turned on
      firstReading = true;
      lastFrequency = 0;

    } else {
      Serial.println("Sound OFF");
      shutdownSound();
    }
  }

  lastButtonState = buttonState;

  // THEREMIN SOUND
  if (soundOn) {

    // Read analog inputs
    int lightValue = analogRead(lightPin);
    int pitchPotValue = analogRead(pitchPotPin);
    int sensitivityPotValue =
      analogRead(sensitivityPotPin);

    // Initialize filters with actual readings
    if (firstReading) {
      smoothLight = lightValue;
      smoothPitchPot = pitchPotValue;
      smoothSensitivityPot = sensitivityPotValue;
    }

    // Smooth light sensor readings
    smoothLight += lightSmoothing *
      (lightValue - smoothLight);

    // Smooth pitch potentiometer readings
    smoothPitchPot += potSmoothing *
      (pitchPotValue - smoothPitchPot);

    // Smooth sensitivity potentiometer readings
    smoothSensitivityPot += potSmoothing *
      (sensitivityPotValue - smoothSensitivityPot);

    // Calculate pitch offset
    float pitchOffset =
      (smoothPitchPot / 1023.0) * 800.0 - 400.0;

    // Calculate sensitivity
    float sensitivity =
      (smoothSensitivityPot / 1023.0) * 100.0;

    // Calculate light sensor effect
    float lightDifference = smoothLight - 512.0;

    float lightEffect =
      lightDifference * sensitivity / 100.0;

    // Calculate target frequency
    float targetFrequency =
      700.0 + pitchOffset + lightEffect;

    targetFrequency =
      constrain(targetFrequency, 100.0, 2000.0);

    // Initialize frequency when turned on
    if (firstReading) {
      smoothFrequency = targetFrequency;
      firstReading = false;
    }

    // Gradually transition between frequencies
    smoothFrequency += frequencySmoothing *
      (targetFrequency - smoothFrequency);

    int pitch = (int)(smoothFrequency + 0.5);

    // Update buzzer only when frequency changes
    if (abs(pitch - lastFrequency) >=
        frequencyDeadband) {

      tone(buzzerPin, pitch);
      lastFrequency = pitch;
    }

    // Serial Monitor updates every 100 ms
    if (millis() - lastSerialTime >= 100) {

      lastSerialTime = millis();

      Serial.print("Light: ");
      Serial.print(smoothLight, 0);

      Serial.print(" | Pitch: ");
      Serial.print(lastFrequency);
      Serial.print(" Hz");

      Serial.print(" | Sensitivity: ");
      Serial.print(sensitivity, 0);
      Serial.println("%");
    }

  } else {
    noTone(buzzerPin);
  }

  delay(5);
}
