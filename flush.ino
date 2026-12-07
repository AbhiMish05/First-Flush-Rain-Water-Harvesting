
const int sensorPin = A0;
const int relayPin = 7;

// Your relay is assumed to be active LOW
const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

// Provisional thresholds based on your readings
const int DIRTY_THRESHOLD = 490;
const int CLEAN_THRESHOLD = 600;

bool valveOpen = false;

void setup() {
  Serial.begin(9600);

  pinMode(relayPin, OUTPUT);

  // Initially keep the valve closed
  digitalWrite(relayPin, RELAY_OFF);

  Serial.println("Rainwater First Flush System Started");
}

void loop() {

  long total = 0;

  // Take 15 turbidity readings
  for (int i = 0; i < 15; i++) {
    total += analogRead(sensorPin);
    delay(100);
  }

  float average = total / 15.0;
  float voltage = average * (5.0 / 1023.0);

  Serial.println("-------------------------");

  Serial.print("Average Turbidity ADC: ");
  Serial.println(average);

  Serial.print("Voltage: ");
  Serial.print(voltage);
  Serial.println(" V");

  // Check water quality
  if (average < DIRTY_THRESHOLD) {

    valveOpen = true;

  }
  else if (average > CLEAN_THRESHOLD) {

    valveOpen = false;

  }

  // Control solenoid valve
  if (valveOpen) {

    digitalWrite(relayPin, RELAY_ON);
    Serial.println("BAD WATER - VALVE OPEN");

  }
  else {

    digitalWrite(relayPin, RELAY_OFF);
    Serial.println("CLEANER WATER - VALVE CLOSED");

  }

  delay(500);
}
