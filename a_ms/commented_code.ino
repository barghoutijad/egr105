const int animationSpeed = 20; //How fast we wait between readings
const int sampleLimit = 100;  // We can only save 100 samples in one batch
const int peakNeeded = 5; // We need 5 bumps (peaks) before calculating
const int average=12; //Amount of values we have to average for SPO2 and BPM

int lightsensorValue = 0; //This holds the newest sensor reading 
int sensorPin = A0; //The sensor is plugged into A0

//Create arrays to hold times 
unsigned long redPeakTimes[20]; //Create an array to hold red peak times
unsigned long irPeakTimes[20]; //Create an array to hold ir peak times
unsigned long redSampleTimes[12][100]; //Create an array to hold red light sample times

// Integers to count sample times
int redPeakTimeIndex = 0;
int irPeakTimeIndex  = 0;

// Arrays to hold spO2 and BPM for 12 periods 
float spO2[12];
float bpmArray[12];


// Create multidimensional arrays to store red and IR data
float redPeriods[12][100];
float irPeriods[12][100];

// These keep track of where we are in the arrays 
int redSampleIndex = 0;   // The index of the red sample data
int redPeriodIndex = 0;   // The index of the red period
int irSampleIndex = 0;    // The index of the IR sample data
int irPeriodIndex = 0;    // The index of the IR period



//Create variables to count how many peaks there are and sPo2 values 
int peakCount = 0; //This counts how many bumps we found 
int SPO2Count= 0;

//Arrays to hold peaks and valleys for ir and red readings
float irmax_vals[20];
float irmin_vals[20];
float redmax_vals[20];
float redmin_vals[20];


// This saves RED data into the right place 
void storeRedSample(float value) { //stores the red data
  //This stores in redPeriods[currentPeriod][currentSample]
  redPeriods[redPeriodIndex][redSampleIndex] = value; //Put the reading into the array 
  redSampleTimes[redPeriodIndex][redSampleIndex] = millis(); //record the time of the red sample
  redSampleIndex++; //move to the next box 

  //if this box is full...
  if (redSampleIndex >= sampleLimit) { 
    memset(redmax_vals, 0, sizeof(redmax_vals)); //Empty the array before we fill it 
    peakfinderred(redPeriods[redPeriodIndex]); //Find bumps 
    redSampleIndex = 0; //Reset to start at beginnging 
    redPeriodIndex = (redPeriodIndex + 1) % 12; //Move on to the next batch (period)
    redPeakTimeIndex=0; //Reset the peaktime index 
  }
}

//This saves the IR data into the right place
void storeIrSample(float value) { 
  irPeriods[irPeriodIndex][irSampleIndex] = value; //Put number in the IR box 
  irSampleIndex++; //Go to next spot 

  // If this batch is full...
  if (irSampleIndex >= sampleLimit) { 
    memset(irmax_vals, 0, sizeof(irmax_vals)); //Empty array before put values in it 
    memset(irmin_vals, 0, sizeof(irmin_vals));  //Empty array before fill it 
    peakfinderir(irPeriods[irPeriodIndex]); // Find bumps and valleys 
    irSampleIndex = 0; //Reset spot 
    irPeriodIndex = (irPeriodIndex + 1) % 12; //Move on to the next batch
    irPeakTimeIndex=0; //Reset peaktime index
  }
}

void setup() {
  pinMode(13, OUTPUT); //RED LED goes on pin 13
  pinMode(8, OUTPUT); //IR LED goes on pin 8
  Serial.begin(9600); //Let the computer talk to Arduino 

}


void loop() {
// Turn RED light on, read sensor
  digitalWrite(13, HIGH); //Turn on red light
  lightsensorValue = analogRead(sensorPin);
  storeRedSample(lightsensorValue); // store the number 
  delay(animationSpeed); //wait 


//Turn RED light off, read again 
  digitalWrite(13, LOW); 
  lightsensorValue = analogRead(sensorPin);
  storeRedSample(lightsensorValue); // store red reading
  delay(animationSpeed);

  //Same idea but now with IR light on 

  digitalWrite(8, HIGH); 
  lightsensorValue = analogRead(sensorPin);
  storeIrSample(lightsensorValue); // store IR reading
  delay(animationSpeed);

//IR light off reading 
  digitalWrite(8, LOW); //Turn off IR light
  lightsensorValue = analogRead(sensorPin);
  storeIrSample(lightsensorValue); // store IR reading
  delay(animationSpeed);

//If there are enough peaks do this....
  if (peakCount >= peakNeeded) {

    //calculate spo2
    float spo2 = spcalc(redmin_vals, redmax_vals,
                        irmin_vals,  irmax_vals); 

    // Calculate bpm
    float bpm  = heartrate(redmax_vals, redPeakTimes); 

    memset(redPeakTimes, 0, sizeof(redPeakTimes) ); //Reset the peaktimes 

    peakCount = 0; //Reset so we can count again


    //If SPO2 is within a certain range, save the values (This helps eliminate false values from noise)
    if (85<spo2 && 100>spo2) {
      spO2[SPO2Count]=spo2; //Store the value at this index
      bpmArray[SPO2Count]=bpm; //Store the value at this index 
      SPO2Count++; //Update the SPO2 count 
    }


    //This adds SPO2 values to find the average over several periods to help the data be more accurate
    if (SPO2Count == average) {

      float sumSpO2 = 0;
      //Add up all the spO2 values 
      for (int i = 0; i < 12; i++) {
          sumSpO2 += spO2[i];
      }
      //Find the average SPO2
      float avgSpO2 = sumSpO2 / average;

      float sumBPM = 0;
      //Add up all the BPM values 
      for (int i = 0; i < 12; i++) {
          sumBPM += bpmArray[i];
      }
      // Find the average BPM
      float avgBPM = sumBPM / average;

      // Print the results nicely 
      Serial.print("SpO2: ");
      Serial.print(avgSpO2, 1);
      Serial.print("%   |   BPM: ");
      Serial.println(avgBPM, 1);

      //Reset the arrays for the next sample
      memset(spO2, 0, sizeof(spO2));
      memset(bpmArray, 0, sizeof(bpmArray));

      SPO2Count = 0; //Reset so we can count again 
    }

  }
}

// This finds peaks (high points) and valleys (low points) in the IR data 
void peakfinderir(float arr[]) {
  int g = 10; //How many neighbors to check 
  int localIndexpeaks = 0;   //Where to save the peak values 
  int localIndexvalleys = 0; //Where to save the valley values 

  //Look through the sample but don't go out of bounds 
  for (int i = g; i < 100 - g; i++) {

    bool ispeak = true;  //Assume it is a peak
    bool isvalley = true; //Assume it is a valley 

    //Check the nearby points 
    for (int j = 1; j <= g; j++) {

      if (arr[i] < arr[i - j] || arr[i] < arr[i + j]) {
        ispeak = false;
      }

      if (arr[i] > arr[i - j] || arr[i] > arr[i + j]) {
        isvalley = false;
      }

      if (!ispeak && !isvalley) break; //Stop early if neigher 
    }
    //If it really is a peak, save it
    if (ispeak && localIndexpeaks < 20) {
      irmax_vals[localIndexpeaks++] = arr[i]; //Save the value 
      irPeakTimes[localIndexpeaks] = millis(); //Save when the peak occured
    }
    //If it really is a valley, save the low point 
    if (isvalley && localIndexvalleys < 20) {
      irmin_vals[localIndexvalleys++] = arr[i];
    }
  }
}

 // This finds peaks and valleys in the RED data   
void peakfinderred(float arr[]) {
  int g = 10;   

  int localIndexpeaks = 0;
  int localIndexvalleys = 0;

  // Look at each point and its neighbors 
  for (int i = g; i < 100 - g; i++) { 

    bool ispeak = true;
    bool isvalley = true;

    for (int j = 1; j <= g; j++) {
      if (arr[i] < arr[i - j] || arr[i] < arr[i + j]) { //the double bars mean or 
        ispeak = false;
      }

      if (arr[i] > arr[i - j] || arr[i] > arr[i + j]) {
        isvalley = false;
      }

      if (!ispeak && !isvalley) break;
    }
    //If it really is a peak store it 
    if (ispeak && localIndexpeaks < 20) {
      redmax_vals[localIndexpeaks] = arr[i];
      redPeakTimes[localIndexpeaks] = redSampleTimes[redPeriodIndex][i]; //Stores the time of red peak
      localIndexpeaks++; //Update localIndex count 
      peakCount++; //Update peak count 
    }
    //If it really is a valley store it 
    if (isvalley && localIndexvalleys < 20) {
      redmin_vals[localIndexvalleys++] = arr[i]; 
    }
  }
}

//This calculates SpO2 using simple math steps
float spcalc(float redmin[], float redmax[],
             float irmin[],  float irmax[]) {

  //Create variables to hold the sums of the data
  float sumRedMax = 0, sumRedMin = 0;
  float sumIrMax  = 0, sumIrMin  = 0;
  //Create integers that count how many peaks and valleys there are 
  int cntRedMax = 0, cntRedMin = 0;
  int cntIrMax  = 0, cntIrMin  = 0;

  for (int i = 0; i < 20; i++) {
    if (redmax[i] != 0) { //If the value isn't zero add it (This is because the arrays hold 20 data points, but not every point in there is filled )
      sumRedMax += redmax[i]; 
      cntRedMax++; //Update the count of red peaks 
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
//Find the average red and ir peak and valley valyes 
  float avgRedMax = sumRedMax / cntRedMax;
  float avgRedMin = sumRedMin / cntRedMin;
  float avgIrMax  = sumIrMax  / cntIrMax;
  float avgIrMin  = sumIrMin  / cntIrMin;

  float R = ((avgRedMax - avgRedMin) / avgRedMin) /
            ((avgIrMax  - avgIrMin ) / avgIrMin );

  return 110 - 25 * R;
}


// This calculates BPM by looking at the total time and the amount of red peaks 
float heartrate(float redmaxvals[], unsigned long redpeaktimes[]) {
  int peakCountred = 0;

  for (int i = 0; i < 20; i++) { //Counts red peaks in array that aren't 0
    if (redmaxvals[i] != 0) {
      peakCountred++;
    }
  }
  //Finds the total time by substracting the time at the first peak by the time of the last peak 
  float totaltime=redpeaktimes[peakCountred-1]-redpeaktimes[0]; 
  return (peakCountred) / totaltime * 60000.0; 

}
