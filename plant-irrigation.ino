 const int sensorPin = A0;
  const int pumpPin1 = 6;
  const int pumpPin2 = 7;

  const unsigned long checkInterval = 180000;
  const int moistureThreshold = 512;

  const bool sensorReadsHighWhenDry = true;

  unsigned long previousMillis = 0;



void setup() {
  Serial.begin(9600);

  
  pinMode(pumpPin1, OUTPUT);
  pinMode(pumpPin2, OUTPUT);

  digitalWrite(pumpPin1, LOW);
  digitalWrite(pumpPin2, LOW);

  Serial.println("Plant watering system ready.");
  Serial.println("Press ENTER in the box above to water manually.");
}

void loop() { 

  if (Serial.available() > 0) {
    char incoming = Serial.read();
    if (incoming == '\n' || incoming == '\r') {

      while (Serial.available() > 0) {
        Serial.read();
      }
      Serial.println("Manual triger received!");
      manualWater();
     previousMillis = millis();
    }
  }

 unsigned long currentMillis = millis();
if (currentMillis - previousMillis >= checkInterval) {
  previousMillis = currentMillis;
  checkAndWater();
  }
}

  void manualWater() {
    digitalWrite(pumpPin1, HIGH);
    digitalWrite(pumpPin2, HIGH);
    Serial.println("Manual pump ON! Press SPACE + ENTER to stop.");

   while (true) {
    if (Serial.available() > 0) {
      char stopChar = Serial.read();
      if (stopChar == ' ') {
        while (Serial.available() > 0) {
          Serial.read();
        }
      digitalWrite(pumpPin1, LOW);
  digitalWrite(pumpPin2, LOW);
      Serial.println("Pump STOPPED.");
      return;
      }
    }
      delay(50);
   }
  }

void checkAndWater() {
  int moistureValue = analogRead(sensorPin);
  Serial.print("Auto-check Moisture Reading: ");
  Serial.println(moistureValue);

  if (isTooDry(moistureValue)) {
    Serial.println("Soil is dry. Pumping water. . .");
    runPumpUntilHalfway();
  } else {
    Serial.println("Soil is moist enough. Skipping pump.");
  }
}

void runPumpUntilHalfway() {
  digitalWrite(pumpPin1, HIGH);
  digitalWrite(pumpPin2, HIGH);
  Serial.println("Press SPACE anytime to emergency stop.");


  while (isTooDry(analogRead(sensorPin))) {

    if (Serial.available() > 0) {
      char stopChar = Serial.read();
      if (stopChar == ' ') {
        while (Serial.available() > 0) {
          Serial.read();
  }
  digitalWrite(pumpPin1, LOW);
  digitalWrite(pumpPin2, LOW);
  Serial.println("Emergency stop! Pump stopped by user.");
  return;
    }
  }
  delay(50);
  }
  digitalWrite(pumpPin1, LOW);
  digitalWrite(pumpPin2, LOW);
  Serial.println("Halfway moisture reached! Pump stopped.");
  }

  bool isTooDry(int reading) {
    if(sensorReadsHighWhenDry) {
      return reading > moistureThreshold;
    } else  {
      return reading < moistureThreshold;
    }
  }