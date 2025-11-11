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
