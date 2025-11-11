void setup() {
  // put your setup code here, to run once:

}

void loop() {
  // put your main code here, to run repeatedly:

}
const int sample_size = 4;     // minimum samples before processing
const int sample_period = 20;  // ms

int ir_values[sample_size];
int red_values[sample_size];

void setup() {
  Serial.begin(9600);
  randomSeed(analogRead(0));
}

void loop() {
  for (int i = 0; i < sample_size; i++) {
    unsigned long start_time = millis();
    long ir_sum = 0;
    long red_sum = 0;
    int count = 0;

    while (millis() - start_time < sample_period) {
      int ir = random(50000, 60000); 
      int red = random(48000, 58000); 
      ir_sum += ir;
      red_sum += red;
      count++;
      delay(1); 
    }

    ir_values[i] = ir_sum / count;
    red_values[i] = red_sum / count;
  }

  // --- Perform simple mock calculations ---
  // (In reality you’d use a formula, but this simulates change)
  float spo2 = 95 + random(-2, 3);  // random SpO2% variation
  float bpm = 70 + random(-5, 5);   // random BPM variation

  // --- Print in a structured format ---
  Serial.print("IR: "); Serial.print(ir_values[sample_size - 1]);
  Serial.print(", RED: "); Serial.print(red_values[sample_size - 1]);
  Serial.print(", SpO2: "); Serial.print(spo2);
  Serial.print(", BPM: "); Serial.println(bpm);

  delay(200); // short pause before next group of samples
}
