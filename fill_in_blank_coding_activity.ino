const int animationSpeed = 20;   // How fast we wait between readings
const int sampleLimit = 100;    // We can only save 100 samples in one batch
const int peakNeeded = 5;       // We need 5 bumps (peaks) before calculating
const int average = 12;

int lightsensorValue = 0;    
int sensorPin = A0;         

// These arrays hold groups of sensor readings
// 1. Write what data type these two arrays are? Hint they include decimal points 
___ max_periodsize[100];
___ periodsstored[12];

// Storage for RED light data and IR light data
float redPeriods[12][100];
float irPeriods[12][100];
float spO2[12];
float bpmArray[12];

// These keep track of where we are in the arrays
// 2. Fill in the data types for each of the variables
____ redSampleIndex = 0;
____ redPeriodIndex = 0;
____ irSampleIndex = 0;
____ irPeriodIndex = 0;

// 3. What symbol needs to be input here?
int peakCount = 0____     
int SPO2Count = 0;

// Arrays to hold the biggest and smallest bumps
// 4. What do I write in this blank if I want this array to contain 100 values 
float irmax_vals[_____];
float irmin_vals[20];
float redmax_vals[20];
float redmin_vals[20];
unsigned long redPeakTimes[20];
unsigned long irPeakTimes[20];
unsigned long redSampleTimes[12][100];

// This checks if we have enough bumps to do math
bool validset(int count) {
  return count >= peakNeeded;
}

// This saves RED data into the right place
void storeRedSample(float value) {

  //5. What index would my data be stored at in the redPeriods array if I am on period 3 and sample number 97
  redPeriods[redPeriodIndex][redSampleIndex] = value;
  redSampleTimes[redPeriodIndex][redSampleIndex] = millis();

  //6. What do I write here if I want to update the SampleIndex by 1
  redSampleIndex____;

  if (redSampleIndex >= sampleLimit) {

    peakfinderred(redPeriods[redPeriodIndex]);
    redSampleIndex = 0;
    redPeriodIndex = (redPeriodIndex + 1) % 12;
  }
}

// This saves IR data into the right place
void storeIrSample(float value) {

  irPeriods[irPeriodIndex][irSampleIndex] = value;
  irSampleIndex____;

  if (irSampleIndex >= sampleLimit) {

    peakfinderir(irPeriods[irPeriodIndex]);
    irSampleIndex = 0;
    irPeriodIndex = (irPeriodIndex + 1) % 12;
  }
}

void setup() {
  pinMode(13, OUTPUT);
  pinMode(8, OUTPUT);
  Serial.begin(9600);
  randomSeed(analogRead(0));
}

void loop() {

  // Turn RED light on, read sensor
  // 7. What two things do I write here to turn the LED on, hint what function and what value?
  _________(13, ____);
  lightsensorValue = analogRead(sensorPin);
  storeRedSample(lightsensorValue);
  delay(animationSpeed);

  digitalWrite(13, LOW);
  lightsensorValue = analogRead(sensorPin);
  storeRedSample(lightsensorValue);
  delay(animationSpeed);

  digitalWrite(8, HIGH);
  lightsensorValue = analogRead(sensorPin);
  storeIrSample(lightsensorValue);
  delay(animationSpeed);

  // IR light off reading
  //8. What do I write here to turn the LED off 
  digitalWrite(8, ____);
  lightsensorValue = analogRead(sensorPin);
  storeIrSample(lightsensorValue);
  delay(animationSpeed);
}

// This finds bumps (high points) in IR data
void peakfinderir(float arr[]) {

  // 9. What data type is g?
  _____ g = 10;

  // Look through the signal but don't go out of bounds
  //10. What do I fill in here if I want the rangeto be between g and 100-g?
  for (int i = g; i < ____; i++) {

    //11. Fill in the blanks with the data type of ispeak and isvalley
    ____ ispeak = true;
    ____ isvalley = true;

    for (int j = 1; j <= g; j++) {
      if (arr[i] < arr[i - j] || arr[i] < arr[i + j]) ispeak = false;
      if (arr[i] > arr[i - j] || arr[i] > arr[i + j]) isvalley = false;
      if (!ispeak && !isvalley) break;
    }

    if (ispeak) irmax_vals[peakCount] = arr[i];
    if (isvalley) {
      irmin_vals[peakCount] = arr[i];
      peakCount++;
    }
  }
}

// This finds bumps in RED data
void peakfinderred(float arr[]) {

  int g = 10;

  // 12. What is the data type of the localIndex
  ____ localIndex = 0;

  for (int i = g; i < sampleLimit - g && localIndex < peakCount; i++) {

    bool ispeak = true;
    bool isvalley = true;

    for (int j = 1; j <= g; j++) {
      //13. What do I write in these blanks if I want to check if the point is less than the point before and after
      if (arr[i] < arr[___] || arr[i] < arr[___]) ispeak = false;
      if (arr[i] > arr[i - j] || arr[i] > arr[i + j]) isvalley = false;
      if (!ispeak && !isvalley) break;
    }

    if (ispeak) redmax_vals[localIndex] = arr[i];
    if (isvalley) {
      redmin_vals[localIndex] = arr[i];
      localIndex++;
    }
  }
}

// This calculates SpO2 using simple math steps
//14. What data type is spcalc? Hint it has decimals 
_____ spcalc(float redmin[], float redmax[], float irmin[], float irmax[]) {

  float avgRedMax = 0, avgRedMin = 0;
  float avgIrMax  = 0, avgIrMin  = 0;

  for (int i = 0; i < peakCount; i++ ) {
    avgRedMax += redmax[i];
    avgRedMin += redmin[i];
    avgIrMax  += irmax[i];
    avgIrMin  += irmin[i];
  }

  avgRedMax /= peakCount;
  avgRedMin /= peakCount;
  avgIrMax  /= peakCount;
  avgIrMin  /= peakCount;

  float R = ((avgRedMax - avgRedMin) / avgRedMin) /
            ((avgIrMax  - avgIrMin ) / avgIrMin );

  // 15. What value should this be? Hint remember the SPO2 formula? 
  return ____ - 25 * R;
}
