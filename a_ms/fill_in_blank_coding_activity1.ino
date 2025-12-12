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
//1. Write what data type these two arrays are? Hint the values they store include decimals 
_____ spO2[12];
_____ bpmArray[12];


// Create multidimensional arrays to store red and IR data
float redPeriods[12][100];
float irPeriods[12][100];

// These keep track of where we are in the arrays 
// 2. Fill in the data types for each of the variables 
___ redSampleIndex = 0;   // The index of the red sample data
___ redPeriodIndex = 0;   // The index of the red period
___ irSampleIndex = 0;    // The index of the IR sample data
___ irPeriodIndex = 0;    // The index of the IR period



//Create variables to count how many peaks there are and sPo2 values 
// 3. What symbol needs to be input here?
int peakCount = 0____ //This counts how many bumps we found 
int SPO2Count= 0 _____

//Arrays to hold peaks and valleys for ir and red readings
// 4. What do I write in this blank if I want these arrays to contain 20 values 
float irmax_vals[___];
float irmin_vals[__];
float redmax_vals[__];
float redmin_vals[__];



// This saves RED data into the right place 
void storeRedSample(float value) { 
//5. What index would my data be stored at in the redPeriods array if I am on period 3, and sample 97? Write it in terms of brackets
  redPeriods[redPeriodIndex][redSampleIndex] = value; //Put the reading into the array 
  redSampleTimes[redPeriodIndex][redSampleIndex] = millis(); //record the time of the red sample
  //6. What do I write here if I want to update the SampleIndex by 1?
  redSampleIndex___; //move to the next box 

  //if this box is full...
  if (redSampleIndex >= sampleLimit) { 
    memset(redmax_vals, 0, sizeof(redmax_vals)); //Empty the array before we fill it 
    memset(redmin_vals, 0, sizeof(redmin_vals));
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
// 7. What two thing do I write here to turn the LED on? Hint what function and what value?
  ___________(13, ____); //Turn on red light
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
//8. What do I write here to the LED off?
  digitalWrite(8, ____); //Turn off IR light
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
    //9. What data type is g?
  ____ g = 10; //How many neighbors to check 
  int localIndexpeaks = 0;   //Where to save the peak values 
  int localIndexvalleys = 0; //Where to save the valley values 

  //Look through the sample but don't go out of bounds 
  //10. What do I fill here if I want the range to be between g and 100-g
  for (int i = g; i < _____; i++) {
    //11. What data type is ispeak and isvalley?
    ____ ispeak = true;  //Assume it is a peak
    ___ isvalley = true; //Assume it is a valley 

    //Check the nearby points 
    for (int j = 1; j <= g; j++) {

      if (arr[i] < arr[i - j] || arr[i] < arr[i + j]) {
        ispeak = false;
      }

      if (arr[i] > arr[i - j] || arr[i] > arr[i + j]) {
        isvalley = false;
      }

      if (!ispeak && !isvalley) break; //Stop early if neither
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
//12. What is the data type of the localIndex?
  ___ localIndexpeaks = 0;
  ___ localIndexvalleys = 0;

  // Look at each point and its neighbors 
  for (int i = g; i < 100 - g; i++) { 

    bool ispeak = true;
    bool isvalley = true;

    for (int j = 1; j <= g; j++) {
        //13. What do I write in these blanks if I want to check if the point is less than the point before and after? (Hint it includes j)
      if (arr[i] < arr[_____] || arr[i] < arr[____]) { //the double bars mean or 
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
redPeakTimes[localIndexpeaks] = 
    redSampleTimes[redPeriodIndex][i]; //Stores the time of red peak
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
//14. What data type is spcalc? Hint it has decinals 

_____ spcalc(float redmin[], float redmax[],
             float irmin[],  float irmax[]) {

//Create variables to hold the sums of the data
  float sumRedMax = 0, sumRedMin = 0;
  float sumIrMax  = 0, sumIrMin  = 0;
//Create integers that count how many peaks and valleys there are 
  int cntRedMax = 0, cntRedMin = 0;
  int cntIrMax  = 0, cntIrMin  = 0;

  for (int i = 0; i < 20; i++) {
    //If the value in redmax isn't zero add the value 
    if (redmax[i] != 0) {
      sumRedMax += redmax[i];
      cntRedMax++; //Update the amount of red peaks 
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

  //Find the average peak and valley for both the IR and RED data 
  float avgRedMax = sumRedMax / cntRedMax;
  float avgRedMin = sumRedMin / cntRedMin;
  float avgIrMax  = sumIrMax  / cntIrMax;
  float avgIrMin  = sumIrMin  / cntIrMin;

  // Do the ratio math for SpO2
  float R = ((avgRedMax - avgRedMin) / avgRedMin) /
            ((avgIrMax  - avgIrMin ) / avgIrMin );
  //15. What value should this be? Hint remeber the SPO2 formula?
  return ____ - 25 * R;
}


// This calculates BPM by looking at the total time and the amount of red peaks 
float heartrate(float redmaxvals[], unsigned long redpeaktimes[]) {
  int peakCountred = 0;

  for (int i = 0; i < 20; i++) { //Counts red peaks in array that aren't 0
    if (redmaxvals[i] != 0) {
      peakCountred++;
    }
  }
  //Finds the total time, by taking the time at the first peak and subtracting it from the time at the last peak 
  float totaltime=redpeaktimes[peakCountred-1]-redpeaktimes[0]; 
  return (peakCountred) / totaltime * 60000.0; 

}

