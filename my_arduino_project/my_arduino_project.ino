int animationSpeed = 20; //The animation speed is 20
int lightsensorValue = 0;
int sensorPin = A0;
float max_periodsize[100]; //The maximum amount of smaples in a period is 100
float periodsstored[12]; //There can only be at max 12 periods stored 

// Create multidimensional arrays to store red and IR data
float redPeriods[12][100];
float irPeriods[12][100];

// Index counters 
int redSampleIndex = 0;   // The index of the red sample data
int redPeriodIndex = 0;   // The index of the red period
int irSampleIndex = 0;    // The index of the IR sample data
int irPeriodIndex = 0;    // The index of the IR period

/*
 * This function controls how many red samples are stored
 * If there are more than 100 samples, it moves onto the next period 
 * If it is at 12 periods, it then will start rewriting data
 * It finds the peaks and valleys, it takes in float value from the serial monitor and outputs an array of red data
 */

void storeRedSample(float value) { //stores the red data
  redPeriods[redPeriodIndex][redSampleIndex] = value;
  redSampleIndex++; //Once a value is stored update the index

  if (redSampleIndex >= 100) { // If the period reaches 100 samples, wrap to next period
    peakfinderred(redPeriods[redPeriodIndex], 100); //Find Red min and max
    redSampleIndex = 0; //Set the sample index to 0
    redPeriodIndex++; //Move on to the next period
    if (redPeriodIndex >= 12) { //If the period index is greater than 12, reset the period index
      redPeriodIndex = 0;  // wrap around
    }
  }
}
/*
 * This function controls how many red samples are stored
 * If there are more than 100 samples, it moves onto the next period 
 * If it is at 12 periods, it then will start rewriting data
 * It finds peaks and valleys of IR data
 * It takes in a float value from serial monitor, and outputs an array of stored ir points
 */

void storeIrSample(float value) { //stores the ir data
  irPeriods[irPeriodIndex][irSampleIndex] = value;
  irSampleIndex++; //Once a value is stored update the index

  if (irSampleIndex >= 100) { // If the period reaches 100 samples, wrap to next period
    peakfinderir(irPeriods[irPeriodIndex], 100); //Find IR min and max
    irSampleIndex = 0; //Set the sample index to 0
    irPeriodIndex++; //Move on to the next period
    if (irPeriodIndex >= 12) { //If the period index is greater than 12, reset the period index
      irPeriodIndex = 0;  // wrap around
    }
  }
}

void setup() {
  pinMode(13, OUTPUT); //Set red light as output
  pinMode(8, OUTPUT); //Set ir light as output
  Serial.begin(9600);
  randomSeed(analogRead(0));
}

void loop() {
  // 
  digitalWrite(13, HIGH); //Turn on red light
  lightsensorValue = analogRead(sensorPin); //read sensor value
  storeRedSample(lightsensorValue); // store red reading
  delay(animationSpeed);

  digitalWrite(13, LOW); //Turn off red light
  lightsensorValue = analogRead(sensorPin); //read sensor value
  storeRedSample(lightsensorValue); // store red reading
  delay(animationSpeed);

  // 
  digitalWrite(8, HIGH); //Turn on IR light
  lightsensorValue = analogRead(sensorPin); //read sensor value
  storeIrSample(lightsensorValue); // store IR reading
  delay(animationSpeed);

  digitalWrite(8, LOW); //Turn off IR light
  lightsensorValue = analogRead(sensorPin); //read sensor value
  storeIrSample(lightsensorValue); // store IR reading
  delay(animationSpeed);
}
/*
 * This function finds the peaks and valleys of the IR data, it takes in the irpoints as floats and the length of the array as an integer
 *It returns two float arrays, one with peaks and one with valleys
 */
void peakfinderir(float irpoints[], int length) {
  int g = 10;
  int peakcount = 0;
  int valleycount = 0;
  float peaksir[100];
  float valleysir[100];
  int currentindex=0;

  for (int i = g; i < length - g; i++) {
    if (
      irpoints[i] > irpoints[i-1] &&
      irpoints[i] > irpoints[i-2] &&
      irpoints[i] > irpoints[i-3] &&
      irpoints[i] > irpoints[i-4] &&
      irpoints[i] > irpoints[i-5] &&
      irpoints[i] > irpoints[i-6] &&
      irpoints[i] > irpoints[i-7] &&
      irpoints[i] > irpoints[i-8] &&
      irpoints[i] > irpoints[i-9] &&
      irpoints[i] > irpoints[i-10] &&
      irpoints[i] > irpoints[i+1] &&
      irpoints[i] > irpoints[i+2] &&
      irpoints[i] > irpoints[i+3] &&
      irpoints[i] > irpoints[i+4] &&
      irpoints[i] > irpoints[i+5] &&
      irpoints[i] > irpoints[i+6] &&
      irpoints[i] > irpoints[i+7] &&
      irpoints[i] > irpoints[i+8] &&
      irpoints[i] > irpoints[i+9] &&
      irpoints[i] > irpoints[i+10]
    ) {
      peaksir[peakcount] = irpoints[i];
      Serial.println(peaksir[peakcount]);
      peakcount++;
    }

    else if (
      irpoints[i] < irpoints[i-1] &&
      irpoints[i] < irpoints[i-2] &&
      irpoints[i] < irpoints[i-3] &&
      irpoints[i] < irpoints[i-4] &&
      irpoints[i] < irpoints[i-5] &&
      irpoints[i] < irpoints[i-6] &&
      irpoints[i] < irpoints[i-7] &&
      irpoints[i] < irpoints[i-8] &&
      irpoints[i] < irpoints[i-9] &&
      irpoints[i] < irpoints[i-10] &&
      irpoints[i] < irpoints[i+1] &&
      irpoints[i] < irpoints[i+2] &&
      irpoints[i] < irpoints[i+3] &&
      irpoints[i] < irpoints[i+4] &&
      irpoints[i] < irpoints[i+5] &&
      irpoints[i] < irpoints[i+6] &&
      irpoints[i] < irpoints[i+7] &&
      irpoints[i] < irpoints[i+8] &&
      irpoints[i] < irpoints[i+9] &&
      irpoints[i] < irpoints[i+10]
    ) {
      valleysir[valleycount] = irpoints[i];
      Serial.println(valleysir[peakcount]);
      valleycount++;
    }
  }
}
/*
 * This function finds the peaks and valleys of the Red data, it takes in the redpoints as floats and the length of the array as an integer
 *It returns two float arrays, one with peaks and one with valleys
 */


void peakfinderred(float redpoints[], int length) {
  int g = 10; // 10 is the number of points a max or min needs to be compared to 
  int peakcount = 0; //There are 0 peaks initially
  int valleycount = 0; //0 valleys initial
  float peaksred[100]; //Create an array for peaks with 100 values
  float valleysred[100]; //Create an array for valleys with 100 values 

  for (int i = g; i < length - g; i++) { // Start at index 10 and end 10 points before the end increasing i by 1 each time
    if ( //If the point at i is greater than 10 of the points before and after store it as a peak, add booleans to check if true or false
      redpoints[i] > redpoints[i-1] &&
      redpoints[i] > redpoints[i-2] &&
      redpoints[i] > redpoints[i-3] &&
      redpoints[i] > redpoints[i-4] &&
      redpoints[i] > redpoints[i-5] &&
      redpoints[i] > redpoints[i-6] &&
      redpoints[i] > redpoints[i-7] &&
      redpoints[i] > redpoints[i-8] &&
      redpoints[i] > redpoints[i-9] &&
      redpoints[i] > redpoints[i-10] &&
      redpoints[i] > redpoints[i+1] &&
      redpoints[i] > redpoints[i+2] &&
      redpoints[i] > redpoints[i+3] &&
      redpoints[i] > redpoints[i+4] &&
      redpoints[i] > redpoints[i+5] &&
      redpoints[i] > redpoints[i+6] &&
      redpoints[i] > redpoints[i+7] &&
      redpoints[i] > redpoints[i+8] &&
      redpoints[i] > redpoints[i+9] &&
      redpoints[i] > redpoints[i+10]
    ) {
      peaksred[peakcount] = redpoints[i]; //update the array at index peak count to include the peak
      Serial.println(peaksred[peakcount]);
      peakcount++; //Add one to the peak count 
    }

    else if ( //If i is less than 10 of the points before and after store it as a valley
      redpoints[i] < redpoints[i-1] &&
      redpoints[i] < redpoints[i-2] &&
      redpoints[i] < redpoints[i-3] &&
      redpoints[i] < redpoints[i-4] &&
      redpoints[i] < redpoints[i-5] &&
      redpoints[i] < redpoints[i-6] &&
      redpoints[i] < redpoints[i-7] &&
      redpoints[i] < redpoints[i-8] &&
      redpoints[i] < redpoints[i-9] &&
      redpoints[i] < redpoints[i-10] &&
      redpoints[i] < redpoints[i+1] &&
      redpoints[i] < redpoints[i+2] &&
      redpoints[i] < redpoints[i+3] &&
      redpoints[i] < redpoints[i+4] &&
      redpoints[i] < redpoints[i+5] &&
      redpoints[i] < redpoints[i+6] &&
      redpoints[i] < redpoints[i+7] &&
      redpoints[i] < redpoints[i+8] &&
      redpoints[i] < redpoints[i+9] &&
      redpoints[i] < redpoints[i+10]
    ) {
      valleysred[valleycount] = redpoints[i]; //update the array at index valley count to include the valley
      Serial.println(valleysred[valleycount]);
      valleycount++; //Add one to the valley count
    }
  }
}

bool validset(int count){
  return count >= 5;
}

float spcalc(float redmin[], float redmax[], float irmin[], float irmax[], int n) {

  float avgRedMax = 0, avgRedMin = 0, avgIrMax = 0, avgIrMin = 0;

  for (int i = 0; i < n; i++ ) {
    avgRedMax += redmax[i];
    avgRedMin += redmin[i];
    avgIrMax  += irmax[i];
    avgIrMin  += irmin[i];
  }
  avgRedMax /= n;
  avgRedMin /= n;
  avgIrMax /= n;
  avgIrMin /= n;

  float num = (avgRedMax - avgRedMin) / avgRedMin;
  float den = (avgIrMax - avgIrMin) / avgIrMin;

  float R = num / den;
  float S = 110 - 25 * R

  return S;

}

float heartrate(unsigned long timeArray [], int n) {
  if (n>2) return -1;

  float totalTimeSeconds = (timeArray[n - 1] / 1000.0):
  float bpm = (n / totalTimeSeconds) * 60.0;

  return bpm:
}

const int sample_size = 5;
const int sample_period = 20;

float ir_values[sample_size];
float red_values[sample_size];

float irmin_vals[sample_size];
float irmax_vals[sample_size];
float redmin_vals[sample_size];
float redmax_vals[sample_size];

unsigned long time_vals[sample_size];

void setup() {
  Serial.begin(9600);
  randomSeed(analogRead(0)); // seed random values
}

void loop() {
  for (int i = 0; i < sample_size; i++) {
    unsigned long start_time = millis();
    long ir_sum = 0;
    long red_sum = 0;
    int count = 0;

    // take multiple readings within 20ms and average them
    while (millis() - start_time < sample_period) {
      int ir = random(50000, 60000);  // simulate IR sensor reading
      int red = random(48000, 58000); // simulate RED sensor reading
      ir_sum += ir;
      red_sum += red;
      count++;
      delay(1); // short pause between readings
    }

    ir_values[i] = ir_sum / count;
    red_values[i] = red_sum / count;

    irmin_vals[i] = ir_values[i] - 50;
    irmax_vals[i] = ir_values[i] + 50;

    redmin_vals[i] = red_values[i] - 50;
    redmax_vals[i] = red_values[i] + 50;
  
    time_vals[i] = millis();
  }
if(!validset(sample_size)) {
  Serial.println("Collecting data...");
  delay(200);
  return;

}
  //nPerform simple mock calculations 
  // (In reality you’d use a formula, but this simulates change)
  float spo2 = spcalc(redmin_vals, redmax_vals, irmin_vals, irmax_vals, sample_size);
  float bpm = heartrate(time_vals, sample_size);

  Serial.print("Sp02: ");
  Serial.print(spo2, 1);
  Serial.print("%   |    BPM: ");
  Serial.println(bpm, 1);

  delay(200); // short pause before next group of samples
}

