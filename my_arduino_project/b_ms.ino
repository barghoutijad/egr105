int animationSpeed = 500;
int lightsensorValue = 0;
int sensorPin = A0;

void setup() {
  pinMode(13, OUTPUT);
  pinMode(12, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  digitalWrite(13, HIGH);
  lightsensorValue = analogRead(sensorPin);
  Serial.println(lightsensorValue);
  delay(animationSpeed);

  digitalWrite(13, LOW);
  lightsensorValue = analogRead(sensorPin);
  Serial.println(lightsensorValue);
  delay(animationSpeed);

  digitalWrite(12, HIGH);
  lightsensorValue = analogRead(sensorPin);
  Serial.println(lightsensorValue);
  delay(animationSpeed);

  digitalWrite(12, LOW);
  lightsensorValue = analogRead(sensorPin);
  Serial.println(lightsensorValue);
  delay(animationSpeed);
}