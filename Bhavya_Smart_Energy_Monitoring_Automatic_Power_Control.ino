/*
  Smart Energy Monitoring & Automatic Power Control System
  UpSkillCampus IoT Internship - Project Prototype

  Project flow:
  Sensors -> Microcontroller/ADC -> Data Processing
           -> Energy Monitoring -> Automatic Load Control

  IMPORTANT:
  This is a safe prototype/template because the internship reports do not
  specify a particular microcontroller or sensor model. The voltage/current
  conversion factors below are therefore placeholders and MUST be calibrated
  for the actual sensors before real measurements are used.

  The analog inputs are treated as conditioned low-voltage sensor signals.
  NEVER connect mains AC directly to an Arduino analog pin.
*/

const int VOLTAGE_SENSOR_PIN = A0;
const int CURRENT_SENSOR_PIN = A1;
const int LOAD_CONTROL_PIN   = 8;

// Prototype ADC settings for a typical 5 V Arduino board.
const float ADC_REFERENCE = 5.0;
const float ADC_MAX       = 1023.0;

// Placeholder conversion factors.
// Replace these after selecting and calibrating the actual sensors.
const float VOLTAGE_SCALE = 100.0;  // sensor volts -> estimated AC volts
const float CURRENT_SCALE = 10.0;   // sensor volts -> estimated amps

// Example automatic-control threshold.
// Change this according to the actual project requirement.
const float MAX_POWER_WATTS = 500.0;

unsigned long previousMillis = 0;
const unsigned long SAMPLE_INTERVAL_MS = 1000;

float readSensorVoltage(int pin) {
  int raw = analogRead(pin);
  return (raw * ADC_REFERENCE) / ADC_MAX;
}

void setup() {
  Serial.begin(9600);

  pinMode(LOAD_CONTROL_PIN, OUTPUT);
  digitalWrite(LOAD_CONTROL_PIN, HIGH);  // Load enabled initially

  Serial.println("========================================");
  Serial.println(" Smart Energy Monitoring & Power Control");
  Serial.println("========================================");
  Serial.println("Prototype started.");
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= SAMPLE_INTERVAL_MS) {
    previousMillis = currentMillis;

    // 1. Read sensor signals through the ADC.
    float voltageSensor = readSensorVoltage(VOLTAGE_SENSOR_PIN);
    float currentSensor = readSensorVoltage(CURRENT_SENSOR_PIN);

    // 2. Convert conditioned sensor signals into project values.
    float voltage = voltageSensor * VOLTAGE_SCALE;
    float current = currentSensor * CURRENT_SCALE;

    // 3. Calculate approximate real-time power.
    float power = voltage * current;

    // 4. Automatic load-control decision.
    bool loadOn = true;

    if (power > MAX_POWER_WATTS) {
      loadOn = false;
      digitalWrite(LOAD_CONTROL_PIN, LOW);
    } else {
      loadOn = true;
      digitalWrite(LOAD_CONTROL_PIN, HIGH);
    }

    // 5. Display monitoring information.
    Serial.println("----------------------------------------");
    Serial.print("Voltage: ");
    Serial.print(voltage, 2);
    Serial.println(" V");

    Serial.print("Current: ");
    Serial.print(current, 2);
    Serial.println(" A");

    Serial.print("Power:   ");
    Serial.print(power, 2);
    Serial.println(" W");

    Serial.print("Load:    ");
    Serial.println(loadOn ? "ON" : "OFF - automatic control");

    // This demonstrates the complete project logic:
    // sensor data -> ADC -> processing -> monitoring -> control.
  }
}
