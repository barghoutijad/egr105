const int animationSpeed = 20;     // How fast we wait between readings
const int sampleLimit = 100;       // We can only save 100 samples in one batch
const int peakNeeded = 5;          // We need 5 bumps (peaks) before calculating

int lightsensorValue = 0;          // This holds the newest sensor reading
int sensorPin = A0;                // The sensor is plugged into A0

// These arrays hold groups of sensor readings
float max_periodsize[100];
float periodsstored[12];

// Storage for RED light data and IR light data
float redPeriods[12][100];
float irPeriods[12][100];

// These keep track of where we are in the arrays
int redSampleIndex = 0;
int redPeriodIndex = 0;
int irSampleIndex = 0;
int irPeriodIndex = 0;

int peakCount = 0;                 // This counts how many bumps we found

// Arrays to hold the biggest and smallest bumps
float irmax_vals[100];
float irmin_vals[100];
float redmax_vals[100];
float redmin_vals[100];
unsigned long time_vals[100];      // When each bump happened

// This checks if we have enough bumps to do math
bool validset(int count) {
  return count >= peakNeeded;
}

// -----------------------------------------------------
// This saves RED data into the right place
// -----------------------------------------------------
void storeRedSample(float value) {

  redPeriods[redPeriodIndex][redSampleIndex] = value;  // Put the number in the box
  redSampleIndex++;                                    // Move to the next box

  // If this box is full…
  if (redSampleIndex >= sampleLimit) {

    peakfinderred(redPeriods[redPeriodIndex], sampleLimit);  // Find bumps
    redSampleIndex = 0;                                       // Start at beginning
    redPeriodIndex = (redPeriodIndex + 1) % 12;               // Move to next batch
  }
}

// -----------------------------------------------------
// This saves IR data into the right place
// -----------------------------------------------------
void storeIrSample(float value) {

  irPeriods[irPeriodIndex][irSampleIndex] = value;  // Put number in the IR box
  irSampleIndex++;                                  // Go to next spot

  // If this batch is full…
  if (irSampleIndex >= sampleLimit) {

    peakfinderir(irPeriods[irPeriodIndex], sampleLimit); // Find bumps
    irSampleIndex = 0;                                    // Reset spot
    irPeriodIndex = (irPeriodIndex + 1) % 12;             // Move to next batch
  }
}

void setup() {
  pinMode(13, OUTPUT);     // Red LED goes on pin 13
  pinMode(8, OUTPUT);      // IR LED goes on pin 8
  Serial.begin(9600);      // Let the computer talk to Arduino
  randomSeed(analogRead(0));
}

void loop() {

  // -----------------------------------------------------
  // Turn RED light on, read sensor
  // -----------------------------------------------------
  digitalWrite(13, HIGH);
  lightsensorValue = analogRead(sensorPin);
  storeRedSample(lightsensorValue); // Save the number
  delay(animationSpeed);            // Wait

  // -----------------------------------------------------
  // Turn RED light off, read again
  // -----------------------------------------------------
  digitalWrite(13, LOW);
  lightsensorValue = analogRead(sensorPin);
  storeRedSample(lightsensorValue);
  delay(animationSpeed);

  // -----------------------------------------------------
  // Same idea but now with IR light on
  // -----------------------------------------------------
  digitalWrite(8, HIGH);
  lightsensorValue = analogRead(sensorPin);
  storeIrSample(lightsensorValue);
  delay(animationSpeed);

  // -----------------------------------------------------
  // IR light off reading
  // -----------------------------------------------------
  digitalWrite(8, LOW);
  lightsensorValue = analogRead(sensorPin);
  storeIrSample(lightsensorValue);
  delay(animationSpeed);

  // -----------------------------------------------------
  // If we don't have enough bumps yet, stop and tell us
  // -----------------------------------------------------
  if (!validset(peakCount)) {
    Serial.print("Peaks: ");
    Serial.print(peakCount);
    Serial.println(" (Need 5+)");
    return;
  }

  // -----------------------------------------------------
  // If we have enough peaks, do the fancy math
  // -----------------------------------------------------
  float spo2 = spcalc(redmin_vals, redmax_vals, irmin_vals, irmax_vals, peakCount);
  float bpm  = heartrate(time_vals, peakCount);

  // Print the results nicely
  Serial.print("SpO2: ");
  Serial.print(spo2, 1);
  Serial.print("%   |   BPM: ");
  Serial.println(bpm, 1);

  peakCount = 0;   // Reset so we can count again
}

// -----------------------------------------------------
// This finds bumps (high points) in IR data
// -----------------------------------------------------
void peakfinderir(float arr[], int len) {

  int g = 10;                     // How many neighbors to check
  int localIndex = peakCount;     // Where to save bumps

  // Look through the signal but don't go out of bounds
  for (int i = g; i < len - g && localIndex < 100; i++) {

    bool ispeak = true;           // Assume it is a peak
    bool isvalley = true;         // Assume it is a valley

    // Check the nearby points
    for (int j = 1; j <= g; j++) {
      if (arr[i] < arr[i - j] || arr[i] < arr[i + j]) ispeak = false;
      if (arr[i] > arr[i - j] || arr[i] > arr[i + j]) isvalley = false;
      if (!ispeak && !isvalley) break;  // Stop early if neither
    }

    // If it really is a peak, save it
    if (ispeak) {
      irmax_vals[localIndex] = arr[i];
      time_vals[localIndex]  = millis();   // Save when bump happened
    }

    // If it's a valley, save the low point
    if (isvalley) {
      irmin_vals[localIndex] = arr[i];
      localIndex++;
    }
  }

  peakCount = localIndex;   // Update global peak counter
}

// -----------------------------------------------------
// This finds bumps in RED data
// -----------------------------------------------------
void peakfinderred(float arr[], int len) {

  int g = 10;
  int localIndex = 0;

  // Look at each point and its neighbors
  for (int i = g; i < len - g && localIndex < peakCount; i++) {

    bool ispeak = true;
    bool isvalley = true;

    for (int j = 1; j <= g; j++) {
      if (arr[i] < arr[i - j] || arr[i] < arr[i + j]) ispeak = false;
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

// -----------------------------------------------------
// This calculates SpO2 using simple math steps
// -----------------------------------------------------
float spcalc(float redmin[], float redmax[], float irmin[], float irmax[], int n) {

  float avgRedMax = 0, avgRedMin = 0;
  float avgIrMax  = 0, avgIrMin  = 0;

  // Add all the max/min values together
  for (int i = 0; i < n; i++ ) {
    avgRedMax += redmax[i];
    avgRedMin += redmin[i];
    avgIrMax  += irmax[i];
    avgIrMin  += irmin[i];
  }

  // Divide to get the averages
  avgRedMax /= n;
  avgRedMin /= n;
  avgIrMax  /= n;
  avgIrMin  /= n;

  // Do the ratio math for SpO2
  float num = (avgRedMax - avgRedMin) / avgRedMin;
  float den = (avgIrMax - avgIrMin) / avgIrMin;

  float R = num / den;
  return 110 - 25 * R;   // Final SpO2 math
}

// -----------------------------------------------------
// This figures out BPM by looking at time between bumps
// -----------------------------------------------------
float heartrate(unsigned long timeArray[], int n) {

  if (n < 2) return -1;       // Can't measure with fewer than 2 bumps

  unsigned long totalInterval = 0;

  // Add up the gaps between bumps
  for (int i = 1; i < n; i++) {
    totalInterval += (timeArray[i] - timeArray[i - 1]);
  }

  float avgIntervalSec = (totalInterval / (n - 1)) / 1000.0;
  float bpm = 60.0 / avgIntervalSec;

  return bpm;
}
