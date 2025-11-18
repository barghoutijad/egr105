int animationSpeed = 20; //The animation speed is 20
int lightsensorValue = 0;
int sensorPin = A0;
float max_periodsize[100]; //The maximum amount of smaples in a period is 100
float periodsstored[12]; //There can only be at max 12 periods stored 

void setup() {
  pinMode(13, OUTPUT); //Set pin13 as output
  pinMode(8, OUTPUT); 
  Serial.begin(9600);
  randomSeed(analogRead(0));

 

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

  digitalWrite(8, HIGH);
  lightsensorValue = analogRead(sensorPin);
  Serial.println(lightsensorValue);
  delay(animationSpeed);

  digitalWrite(8, LOW);
  lightsensorValue = analogRead(sensorPin);
  Serial.println(lightsensorValue);
  delay(animationSpeed);
}

void peakfinderir(float irpoints[], int length) {
  int g = 10; // 10 is the number of points a max or min needs to be compared to 
  int peakcount = 0; //There are 0 peaks initially
  int valleycount = 0; //0 valleys initial
  float peaksir[100]; //Create an array for peaks with 100 values
  float valleysir[100]; //Create an array for valleys with 100 values
  int currentindex=0;

  for (int i = g; i < length - g; i++) {// Start at index 10 and end 10 points before the end increasing i by 1 each time
    if ( //If the point at i is greater than 10 of the points before and after store it as a peak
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
      peaksir[peakcount] = irpoints[i]; //update the array at index peak count to include the peak
      Serial.println(peaksir[peakcount]);
      peakcount++; //Add one to the peak count 
    }

    else if ( //If i is less than 10 of the points before and after store it as a valley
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
      valleysir[valleycount] = irpoints[i]; //update the array at index valley count to include the valley
      Serial.println(valleysir[valleycount]);
      valleycount++; //Add one to the valley count
    }
  }
}

void peakfinderred(float redpoints[], int length) {
  int g = 10; // 10 is the number of points a max or min needs to be compared to 
  int peakcount = 0; //There are 0 peaks initially
  int valleycount = 0; //0 valleys initial
  float peaksred[100]; //Create an array for peaks with 100 values
  float valleysred[100]; //Create an array for valleys with 100 values 

  for (int i = g; i < length - g; i++) { // Start at index 10 and end 10 points before the end increasing i by 1 each time
    if ( //If the point at i is greater than 10 of the points before and after store it as a peak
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