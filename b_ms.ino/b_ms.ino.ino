void setup() {
  // put your setup code here, to run once:
  float max_periodsize[100];  //The maximum period size is 100
  float periodstored[12];     //The maximum periods that can be stored is 12
  float test_array[12] = {0, 1, 2, 3, 4, 3, 4, 5, 6, 5, 4, 3};
  float found_max = find_max_interval(test_array, 5, 8);
  Serial.println(found_max);
}

void loop() {
  // put your main code here, to run repeatedly:
  int currentindex = 0;  //Intialize the current index as 0
}

/*
void peakfinderir(float time[], float points[], float interval[]) {
  float truepeaksir[100];    //Make an array called true peaks
  float truevalleysir[100];  // Make an array called true valleys
  int i = 0;                 //Initialize i as 0
  // While i is less than maximum point
  while
    i < (length - 1);             //While i is less than the length of the array
  float intervalvalues[100];      // Create an array with 100 points for interval values
  float intervaltimevalues[100];  // Create an array with 100 points for interval times
  int g = i + 1;                  // g represents the point of interest, it is a point greater than the intial point for an interval
  // While g is less than the length of time and the time between that point and the point before is less than the interval, add the point to interval values list
  while
    g < length and time[g] - time[i] < interval;             // if time at point g and the first time at the interval is less than the interval, add that point to the inverval values list
  float intervalvalues[currentindex] = (points[g]);          //Add interval point to the interval values array
            float intervaltimevalues[currentindex]=time[g]); //Add interval time to the interval values array
            int g++;                                         // Add one to g
            int currentindex++;                              // update current index
            int i = g;                                       //set the first index at the interval equal to g, once the interval has concluded
            truepeaksir.append(max(intervalvalues));
            if g
              == len(time);  // if the code reaches the end point break
            break;
            truevalleysir.append(min(intervalvalues));
            return (truepeaksir, truevalleysir);
}
*/

void find_max_interval(float data[], int start_ind, ind end_ind) {
  float max = data[start_ind];
  for (int i = start + 1; i < end : i++) {
    if (data[i] > max) {
      max = data[i];
    }
    return max;
  }

  //serial.print(peakfinderir)
