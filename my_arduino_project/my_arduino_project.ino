const int animationSpeed = 20;//The animation speed is 20
const int sampleLimit = 100; 
const int peakNeeded = 5;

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

int peakCount = 0; 
float irmax_vals[100];
float irmin_vals[100];
float redmax_vals[100];
float redmin_vals[100];
unsigned long time_vals[100];

bool validset(int count) {
  return count >= peakNeeded;
}
/*
 * This function controls how many red samples are stored
 * If there are more than 100 samples, it moves onto the next period 
 * If it is at 12 periods, it then will start rewriting data
 * It finds the peaks and valleys, it takes in float value from the serial monitor and outputs an array of red data
 */

void storeRedSample(float value) { //stores the red data
  redPeriods[redPeriodIndex][redSampleIndex] = value;
  redSampleIndex++; //Once a value is stored update the index

  if (redSampleIndex >= sampleLimit) { // If the period reaches 100 samples, wrap to next period
    peakfinderred(redPeriods[redPeriodIndex], sampleLimit); //Find Red min and max
    redSampleIndex = 0; //Set the sample index to 0
    redPeriodIndex = (redPeriodIndex + 1) % 12; //Move on to the next period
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

  if (irSampleIndex >= sampleLimit) { // If the period reaches 100 samples, wrap to next period
    peakfinderir(irPeriods[irPeriodIndex], sampleLimit); //Find IR min and max
    irSampleIndex = 0; //Set the sample index to 0
    irPeriodIndex = (irPeriodIndex + 1) % 12; //Move on to the next period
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
  lightsensorValue= analogRead(sensorPin);
  storeRedSample(lightsensorValue); // store red reading
  delay(animationSpeed);

  digitalWrite(13, LOW); //Turn off red light
  lightsensorValue= analogRead(sensorPin);
   // store red reading
  delay(animationSpeed);

  // 
  digitalWrite(8, HIGH); //Turn on IR light
  lightsensorValue= analogRead(sensorPin);
  storeIrSample(lightsensorValue); // store IR reading
  delay(animationSpeed);

  digitalWrite(8, LOW); //Turn off IR light
  lightsensorValue= analogRead(sensorPin);
  delay(animationSpeed);

  // This section of code causes the board to not display data if there are less than 5 peaks 
  if (!validset(peakCount)) {
    Serial.print("Peaks: ");
    Serial.print(peakCount);
    Serial.println(" (Need 5+)"); 
    return;
  }
  
  float spo2 = spcalc(redmin_vals, redmax_vals, irmin_vals, irmax_vals, peakCount);
  float bpm  = heartrate(time_vals, peakCount);

  Serial.print("SpO2: ");
  Serial.print(spo2, 1);
  Serial.print("%   |   BPM: ");
  Serial.println(bpm, 1);
  peakCount = 0;

}

/*
 * This function finds the peaks and valleys of the IR data, it takes in the irpoints as floats and the length of the array as an integer
 *It compares one point to ten points before and after to determine if its a peak or valley
 *It returns two float arrays, one with peaks and one with valleys
 */
void peakfinderir(float arr[], int len) {
  int g = 10; // amount of neighboring points a single point is compared to 
  for (int i = g; i < len - g; i++) { // for i in range 10, to 90
    bool ispeak = true; //is peak is initially true
    bool isvalley = true; //is valley is initially true

    for (int j = 1; j <= g; j++) { // This loops through ten points before and after
      if (arr[i] <= arr[i - j] || arr[i] <= arr[i + j]) { //If a point is less than point before or after (double bars mean or), is peak is false
        ispeak = false;
      }
      if (arr[i] >= arr[i - j] || arr[i] >= arr[i + j]) { //If a point is greater than point before or after isvalley is false
        isvalley = false;
      }
      if (!ispeak && !isvalley) break; //if there is not a peak or valley leave
    }

    if (ispeak) {
      irmax_vals[i] = arr[i]; //add the peak to an array 
    }
    if (isvalley) {
      irmin_vals[i] = arr[i]; // add valley to an array 
    }
  }
}

 /*
 * This function finds the peaks and valleys of the Red data, it takes in the irpoints as floats and the length of the array as an integer
 *It compares one point to ten points before and after to determine if its a peak or valley
 *It returns two float arrays, one with peaks and one with valleys
 */     
void peakfinderred(float arr[], int len) {
  int g = 10; // amount of neighboring points a single point is compared to 
  int peakcount=0;
  for (int i = g; i < len - g; i++) { // for i in range 10, to 90
    bool ispeak = true; //is peak is initially true
    bool isvalley = true; //is valley is initially true

    for (int j = 1; j <= g; j++) { // This loops through ten points before and after
      if (arr[i] <= arr[i - j] || arr[i] <= arr[i + j]) { //If a point is less than point before or after (double bars mean or), is peak is false
        ispeak = false;
      }
      if (arr[i] >= arr[i - j] || arr[i] >= arr[i + j]) { //If a point is greater than point before or after isvalley is false
        isvalley = false;
      }
      if (!ispeak && !isvalley) break; //if there is not a peak or valley leave
    }

    if (ispeak) {
      redmax_vals[i] = arr[i];  //add the peak to an array 
      peakcount++;
    }
    if (isvalley) {
      redmin_vals[i] = arr[i]; // add valley to an array 
    }
  }
}
 

//  
/*
 * This function takes in the valleys and peaks for the red and ir data and an integer
 *It finds the average max and min for the red and ir data
 *Using the averages it calculates sPO2 and returns it 
 */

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
  avgIrMax  /= n;
  avgIrMin  /= n;

  float num = (avgRedMax - avgRedMin) / avgRedMin;
  float den = (avgIrMax - avgIrMin) / avgIrMin;

  float R = num / den;
  float S = 110 - 25 * R;

  return S;
}

/*
 * This function takes a time array and an integer 
 *It calculates heart rate from finding the time between a peak and a valley, a heartbeat
 *It then finds the average heartbeat time
 *It returns the heartrate

 */

float heartrate(unsigned long timeArray[], int n) {

  if (n < 2) return -1;

  unsigned long totalInterval = 0;
  int validIntervals = 0;
  const unsigned long MIN_HEART_INTERVAL = 300;
  
  for (int i = 1; i < n; i++) {
    long Interval = (long)timeArray[i] - (long)timeArray[i - 1]; // this finds the length of a heartbeat and adds them
    if (Interval > MIN_HEART_INTERVAL) {
      totalInterval += Interval;
      validIntervals++;
    }
  }

  if (validIntervals < 2) return -1;
  float avgIntervalSec = totalInterval / (validIntervals * 1000.0); //finds the average interval and divides by 1000
  float bpm = 60.0 / avgIntervalSec;

  return bpm;
}

