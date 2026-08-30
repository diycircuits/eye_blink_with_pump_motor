#define IR_SENSOR 4     // IR sensor on D4
#define RELAY_PUMP 8
#define RELAY_MOTOR 9
#define BUZZER 7        // buzzer Arduino pin par lagao

unsigned long eyeCloseStart = 0;
bool eyeClosed = false;

void setup() {
  pinMode(IR_SENSOR, INPUT);
  pinMode(RELAY_PUMP, OUTPUT);
  pinMode(RELAY_MOTOR, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  // Initial state
  digitalWrite(RELAY_PUMP, HIGH);   // Pump OFF
  digitalWrite(RELAY_MOTOR, LOW); // Motor ON
  digitalWrite(BUZZER, HIGH);       // Buzzer OFF

  Serial.begin(9600);
  Serial.println("System Started...");
}

void loop() {
  int eyeState = digitalRead(IR_SENSOR);  
  // मान लो: 0 = बंद (close), 1 = खुला (open)

  if (eyeState == LOW) { // Eye closed
    if (!eyeClosed) {
      eyeClosed = true;
      eyeCloseStart = millis();
      Serial.println("Eye Closed Detected...");
    }

    unsigned long duration = millis() - eyeCloseStart;

    if (duration >= 3000) {
      digitalWrite(RELAY_PUMP, LOW);   // Pump ON
      digitalWrite(RELAY_MOTOR, HIGH);   // Motor OFF
      digitalWrite(BUZZER, LOW);       // Buzzer ON
      Serial.println(">> 3 sec: Pump ON, Motor OFF, Buzzer ON");
    }

  } else { // Eye open
    if (eyeClosed) {
      Serial.println("Eye Opened...");
      Serial.println("Resetting: Pump OFF, Motor ON, Buzzer OFF");
    }
    eyeClosed = false;

    digitalWrite(RELAY_PUMP, HIGH);   // Pump OFF
    digitalWrite(RELAY_MOTOR, LOW); // Motor ON
    digitalWrite(BUZZER, HIGH);       // Buzzer OFF
  }
}
