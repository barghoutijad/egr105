const int animationSpeed = 20;//The animation speed is 20
const int sampleLimit = 100; 
const int peakNeeded = 4;

int lightsensorValue = 0;
int sensorPin = A0;

unsigned long redPeakTimes[20];
unsigned long irPeakTimes[20]; 
unsigned long redSampleTimes[12][100];

int redPeakTimeIndex = 0;
int irPeakTimeIndex  = 0;


float max_periodsize[100]; //The maximum amount of smaples in a period is 100
float periodsstored[12]; //There can only be at max 12 periods stored 

// Create multidimensional arrays to store red and IR data
float redPeriods[12][100];
float irPeriods[12][100];

//Test Data from C Milestone 
float testirPeaks[20] = {
  20277.86, 20271.74, 20279.66, 20274.79,
  20273.04, 20280.58, 20272.83
};

float testirValleys[20] = {
  19964.89, 19961.41, 19964.28,
  19964.07, 19964.70, 19957.69
};

float testredPeaks[20] = {
  22173.75, 22178.13, 22187.8,
  22175.76, 22182.96, 22185.88, 22186.36
};

float testredValleys[20] = {
  22009.57, 21999.15, 22001.61,
  22008.21, 22008.88, 22003.03
};

// Index counters 
int redSampleIndex = 0;   // The index of the red sample data
int redPeriodIndex = 0;   // The index of the red period
int irSampleIndex = 0;    // The index of the IR sample data
int irPeriodIndex = 0;    // The index of the IR period

float irmax_vals[20];
float irmin_vals[20];
float redmax_vals[20];
float redmin_vals[20];
int peakCount = 0;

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
redSampleTimes[redPeriodIndex][redSampleIndex] = millis();
  redSampleIndex++; //Once a value is stored update the index

  if (redSampleIndex >= sampleLimit) { // If the period reaches 100 samples, wrap to next period
    memset(redmax_vals, 0, sizeof(redmax_vals));
    memset(redmin_vals, 0, sizeof(redmin_vals));
    peakfinderred(redPeriods[redPeriodIndex]); //Find Red min and max
    redSampleIndex = 0; //Set the sample index to 0
    redPeriodIndex = (redPeriodIndex + 1) % 12; //Move on to the next period
    redPeakTimeIndex=0;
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
    memset(irmax_vals, 0, sizeof(irmax_vals));
    memset(irmin_vals, 0, sizeof(irmin_vals));
    memset(irPeakTimes, 0, sizeof(irPeakTimes) );
    peakfinderir(irPeriods[irPeriodIndex]); //Find IR min and max
    irSampleIndex = 0; //Set the sample index to 0
    irPeriodIndex = (irPeriodIndex + 1) % 12; //Move on to the next period
    irPeakTimeIndex=0;
  }
}

void setup() {
  pinMode(13, OUTPUT); //Set red light as output
  pinMode(8, OUTPUT); //Set ir light as output
  Serial.begin(9600);
  randomSeed(analogRead(0));

  // Test SpO2 calculation using known data
}

void loop() {

  digitalWrite(13, HIGH); //Turn on red light
  lightsensorValue = analogRead(sensorPin);
  storeRedSample(lightsensorValue); // store red reading
  delay(animationSpeed);

  digitalWrite(13, LOW); //Turn off red light
  lightsensorValue = analogRead(sensorPin);
  storeRedSample(lightsensorValue); // store red reading
  delay(animationSpeed);

  digitalWrite(8, HIGH); //Turn on IR light
  lightsensorValue = analogRead(sensorPin);
  storeIrSample(lightsensorValue); // store IR reading
  delay(animationSpeed);

  digitalWrite(8, LOW); //Turn off IR light
  lightsensorValue = analogRead(sensorPin);
  storeIrSample(lightsensorValue); // store IR reading
  delay(animationSpeed);

    float testspo2 = spcalc(testredValleys, testredPeaks,
                          testirValleys,  testirPeaks);


  if (peakCount >= peakNeeded) {
    float spo2 = spcalc(redmin_vals, redmax_vals,
                        irmin_vals,  irmax_vals);

    float bpm  = heartrate(redmax_vals, redPeakTimes); 

    memset(redPeakTimes, 0, sizeof(redPeakTimes) );

    peakCount = 0;

    if (spo2 < 100 && spo2 > 85) {
      Serial.print("SpO2: ");
      Serial.print(spo2, 1);
      Serial.print("%   |   BPM: ");
      Serial.println(bpm, 1);
    }
  }
}

/*
 * This function finds the peaks and valleys of the IR data, it takes in the irpoints as floats and the length of the array as an integer
 *It compares one point to ten points before and after to determine if its a peak or valley
 *It returns two float arrays, one with peaks and one with valleys
 */
void peakfinderir(float arr[]) {
  int g = 10;
  int localIndexpeaks = 0;   
  int localIndexvalleys = 0;

  for (int i = g; i < 100 - g; i++) {

    bool ispeak = true;  
    bool isvalley = true;

    for (int j = 1; j <= g; j++) {

      if (arr[i] < arr[i - j] || arr[i] < arr[i + j]) {
        ispeak = false;
      }

      if (arr[i] > arr[i - j] || arr[i] > arr[i + j]) {
        isvalley = false;
      }

      if (!ispeak && !isvalley) break;
    }

    if (ispeak && localIndexpeaks < 20) {
      irmax_vals[localIndexpeaks++] = arr[i];
      irPeakTimes[localIndexpeaks] = millis();
    }

    if (isvalley && localIndexvalleys < 20) {
      irmin_vals[localIndexvalleys++] = arr[i];
    }
  }
}

 /*
 * This function finds the peaks and valleys of the Red data, it takes in the irpoints as floats and the length of the array as an integer
 *It compares one point to ten points before and after to determine if its a peak or valley
 *It returns two float arrays, one with peaks and one with valleys
 */     
void peakfinderred(float arr[]) {
  int g = 10;   

  int localIndexpeaks = 0;
  int localIndexvalleys = 0;

  for (int i = g; i < 100 - g; i++) { 

    bool ispeak = true;
    bool isvalley = true;

    for (int j = 1; j <= g; j++) {

      if (arr[i] < arr[i - j] || arr[i] < arr[i + j]) {
        ispeak = false;
      }

      if (arr[i] > arr[i - j] || arr[i] > arr[i + j]) {
        isvalley = false;
      }

      if (!ispeak && !isvalley) break;
    }

    if (ispeak && localIndexpeaks < 20) {
      redmax_vals[localIndexpeaks] = arr[i];
redPeakTimes[localIndexpeaks] =
    redSampleTimes[redPeriodIndex][i];
localIndexpeaks++;
peakCount++;
redPeakTimeIndex++;
    }

    if (isvalley && localIndexvalleys < 20) {
      redmin_vals[localIndexvalleys++] = arr[i];
    }
  }
}

//  
/*
 * This function takes in the valleys and peaks for the red and ir data and an integer
 *It finds the average max and min for the red and ir data
 *Using the averages it calculates sPO2 and returns it 
 */

float spcalc(float redmin[], float redmax[],
             float irmin[],  float irmax[]) {

  float sumRedMax = 0, sumRedMin = 0;
  float sumIrMax  = 0, sumIrMin  = 0;

  int cntRedMax = 0, cntRedMin = 0;
  int cntIrMax  = 0, cntIrMin  = 0;

  for (int i = 0; i < 20; i++) {

    if (redmax[i] != 0) {
      sumRedMax += redmax[i];
      cntRedMax++;
    }

    if (redmin[i] != 0) {
      sumRedMin += redmin[i];
      cntRedMin++;
    }

    if (irmax[i] != 0) {
      sumIrMax += irmax[i];
      cntIrMax++;
    }

    if (irmin[i] != 0) {
      sumIrMin += irmin[i];
      cntIrMin++;
    }
  }

  if (cntRedMax == 0 || cntRedMin == 0 ||
      cntIrMax  == 0 || cntIrMin  == 0) {
    return -1;
  }

  float avgRedMax = sumRedMax / cntRedMax;
  float avgRedMin = sumRedMin / cntRedMin;
  float avgIrMax  = sumIrMax  / cntIrMax;
  float avgIrMin  = sumIrMin  / cntIrMin;

  float R = ((avgRedMax - avgRedMin) / avgRedMin) /
            ((avgIrMax  - avgIrMin ) / avgIrMin );

  return 110 - 25 * R;
}

/*
 * This function takes a time array and an integer 
 *It calculates heart rate from finding the time between a peak and a valley, a heartbeat
 *It then finds the average heartbeat time
 *It returns the heartrate
 */

float heartrate(float redmaxvals[], unsigned long redpeaktimes[]) {
  int peakCountred = 0;

  for (int i = 0; i < 20; i++) {
    if (redmaxvals[i] != 0) {
      peakCountred++;
    }
  }

  float totaltime=redpeaktimes[peakCountred-1]-redpeaktimes[0];
  return (peakCountred) / totaltime * 6 * 6000.0;

}

