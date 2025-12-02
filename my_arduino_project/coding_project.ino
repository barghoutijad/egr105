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
  storeRedSample(lightsensorValue); // store red reading
  delay(animationSpeed);

  // 
  digitalWrite(8, HIGH); //Turn on IR light
  lightsensorValue= analogRead(sensorPin);
  storeIrSample(lightsensorValue); // store IR reading
  delay(animationSpeed);

  digitalWrite(8, LOW); //Turn off IR light
  lightsensorValue= analogRead(sensorPin);
  storeIrSample(lightsensorValue); // store IR reading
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
  int g = 10;
  int localIndex = peakCount;   //Helps keep track of where the peaks and valleys are stored

  for (int i = g; i < 100 - g; i++) {

    bool ispeak = true;  //initially set the point as a peak
    bool isvalley = true; //initially set the point as a valley
       // Compare against 10 neighbors before and after
    for (int j = 1; j <= g; j++) {

      if (arr[i] < arr[i - j] || arr[i] < arr[i + j]) { //If the point is less than the one before or after it is no longer a peak
        ispeak = false;
      }

      if (arr[i] > arr[i - j] || arr[i] > arr[i + j]) { //If the point is greater than the point before or after it is no longer a valley, the double bars mean or 
        isvalley = false;
      }

      if (!ispeak && !isvalley) break;
    }

    if (ispeak) {
      irmax_vals[localIndex] = arr[i];
      time_vals[localIndex]  = millis(); 
      localIndex++;  // heartbeat timing
    }

    if (isvalley) {
      irmin_vals[localIndex] = arr[i];
      time_vals[localIndex]  = millis(); 
      localIndex++;   // advance IR index
    }
  }

  peakCount = localIndex;  // update global count
}


 /*
 * This function finds the peaks and valleys of the Red data, it takes in the irpoints as floats and the length of the array as an integer
 *It compares one point to ten points before and after to determine if its a peak or valley
 *It returns two float arrays, one with peaks and one with valleys
 */     
void peakfinderred(float arr[], int len) {
  int g = 10;   

  int localIndex = 0; //Helps keep track of where the peaks and valleys are stored

  for (int i = g; i < 100 - g; i++) { 

    bool ispeak = true; //initially set the point as a peak
    bool isvalley = true; //initially set the point as a valley

    // Compare against 10 neighbors before and after
    for (int j = 1; j <= g; j++) {

      if (arr[i] < arr[i - j] || arr[i] < arr[i + j]) { //If the point is less than the one before or after it is no longer a peak
        ispeak = false;
      }

      if (arr[i] > arr[i - j] || arr[i] > arr[i + j]) { //If the point is greater than the point before or after it is no longer a valley, the double bars mean or 
        isvalley = false;
      }

      if (!ispeak && !isvalley) break; //if it is not a peak and not a valley exit
    }

    if (ispeak) {
      redmax_vals[localIndex] = arr[i];
      time_vals[localIndex]  = millis(); 
      localIndex++;
    }

    if (isvalley) {
      redmin_vals[localIndex] = arr[i];
      time_vals[localIndex]  = millis(); 
      localIndex++; // advance red index to match IR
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
 float heartrate(timeArray[], redMax) {
  for (int i=0; 100; i++) {
    if (redMax[i]!=0) {
      int n++;
    }

  }
 }
float heartrate(unsigned long timeArray[], int n) {

  if (n < 2) return -1;

  unsigned long totalInterval = 0;

  for (int i = 1; i < n; i++) {
    totalInterval += (timeArray[i] - timeArray[i - 1]); // this finds the length of a heartbeat and adds them
  }

  float avgIntervalSec = (totalInterval / (n - 1)) / 1000.0; //finds the average interval and divides by 1000
  float bpm = 60.0 / avgIntervalSec;

  return bpm;
}
