# PulseOx 2

## Description
Widespread illnesses such as the flu, COVID-19, and other respiratory infections have made breathing-related health issues increasingly common. A pulse oximeter measures the oxygen in the blood, which can then be used to determine if a patient is having extensive breathing issues. Our project is to create a pulse oximeter using an Arduino board. Knowing blood oxygen levels is crucial to seeing if a person is getting enough oxygen. Our body needs oxygen to function, and if a person is not getting enough oxygen, their body shuts down. SPO2 levels less than 88% are considered critical. Our device hopes to alert patients when they need additional oxygen. 

### Background

A *pulse oximeter* gives a fast, non-invasive estimation of how much hemoglobin in the body is saturated with oxygen. It works by measuring the absorption of light and the light emission of two different types of hemoglobin: taut(T) and relaxed (R). *Taut Hemoglobin* or *T Hemoglobin* is the hemoglobin in a deoxygenated state, and *Relaxed Hemoglobin* or *R Hemoglobin* is the hemoglobin in an oxygenated state. 

*Blood Oxygen Saturation (SpO2)* is the percentage of hemoglobin in the body that is carrying oxygen. It is important because it tells medical professionals how well the tissues and organs of the body are being supplied with oxygen. 
Blood Oxygen Saturation is calculated by the ratio of T hemoglobin to R hemoglobin. The formula follows: Hb[O2]/(Hb[O2]+[Hb]).

*Heart Rate* is the number of times the heart beats in one minute. Heart rate is an indicator of overall health, and an abnormal or unhealthy heart rate can point to larger and more grave health issues. 
Heart rate is calculated by counting the number of times the heart beats in a given amount of time (ex: 15 seconds) and multiplying that amount of time by a number that yields 60 seconds (ex: 15x4=60). The formula follows: (number of beats in 15 seconds)x4.
Heart rate can also be calculated by analyzing IR Resistances (in Ohms) and times (in milliseconds). IR stands for *infrared light*, and resistances refer to how the phototransistor's electrical resistance changes in response to variations in the amount of infrared light it detects. As blood volume fluctuates with each heartbeat, the phototransistor's resistance changes over a span of time (in milliseconds), which is then converted into a measurable electrical signal to track pulse rate.

## Features
Our project makes a low fidelity pulse oximeter. Our pulse oximeter stores the IR and Red data values and then finds their the IR and Red peaks and valleys. With this infromation, it then finds blood oxygen saturation and heart rate. Our solution also rewrites old pulse oximeter data because a microcontroller can only hold a certian amount fo data. 

One aspect of the code is to find peaks and valleys. This involves several functions. Void peakfinderir takes in ir points that are stored and the length of the data array (100). It compares one point in the array to ten points before and after. If the point is greater than 10 points before and after it is a peak and if it is less than 10 points before and after it is a valley. This function then returns an array of ir peaks and an array of ir valleys. Void peakfinderred works exactly the same. The only difference is that it uses the red data from the serial monitor. These two functions also rely on voidredsamples and voidirsamples. These two functions take in a float value of the red and ir points from the serial monitor. It stores each point in an array. Once there are 100 points in the array it activates the peakfinder functions and moves on to the next period. It returns the peaks and valleys of a sample. 

Another aspect is to calculate SPO2. The SPO2 function takes in the arrays of red valleys and peaks and ir valleys and peaks. It finds the average of these points and uses it to calculate SPO2. 

The heartrate function takes in the time of a sample and the redPeaks. It uses redPeaks to find the number of peaks. It then calculates BPM using the total time and the redpeak count. It returns an integer. 

Additionally, we chose to adapt our Arduino code to make a lesson for Duke Ignite students. Our lesson walks middle school students through what a pulse oximeter is and how it works. Then we talk about basic coding techniques such as data types, conditional statements, and for loops. Additionally, we talk about basic Arduino coding. After the students learn these techniques, we created a fill-in-the-blank coding activity (fill_in_blank_coding_activity1.ino) for the students to do in groups. Lastly, we end our lesson by going over the answers, providing a demonstration of the working code, and a brief group reflection on computing. 

Our goal for our lesson plan is show how coding can be applied to many real world scenarios and how coding is involved in things most people might not think about. Additionally, we aim for the students to learn how to work collarboratively in a group to solve coding problems. This past semester in EGR 105, we constantly relied on the people at our table to help us solve problems or remember how to use a certain coding technique. I want the middle schoolers in this lesson to have the same experience. 

The fill in the blank activity mostly asks questions on data types and for loops. We felt like these concepts were more understandable to middle schoolers. Additionally, there are comments on almost every line of the code to help walk the middle schoolers through the process. We made the comments less technical to help them have a better understanding. 

![Lesson Plan](LessonPlan.png "Lesson Plan")
Link to Duke Ignite Presentation:<https://prodduke-my.sharepoint.com/:p:/g/personal/beb76_duke_edu/IQBuYUPMWDZETJnXLNdMn7CxAdrtJdkR6_SA0SlR6JtCtMA?e=zS06jM>


### Roles


#### Bernadette C Milestone

I mainly worked on the code to find the peaks and valleys of the red points and IR points. The code is the same for both functions, but it should be able to work properly even though the red and IR data are slightly different. To run these functions, you need the time, the IR points, the red points, and an interval. The interval is the time it takes for the data to go from its ground value (the average between the max and min) to its ground value again twice. For the time_1_ms data sets, the interval is 730ms, and for the time_2_ms data sets, the interval is 430ms. I originally wrote a function where the interval did not need to be known; however, it did not properly work for data sets with more noise. The output for these functions should be two lists, one containing all the peaks for the data and one containing all the valleys. 

#### Bernadette B Milestone
For the B milestone, I worked on translating my ir and red peak and valley finder functions to Arduino code. This involved figuring out arduino syntax and slightly altering my code to work with arduino. For example, len is not a function on Arduino, so I had to alter my code. Originally my code took in the interval, but after further evaluation I realized that finding the interval wasn't feasible on arduino. I changed my code, so that a peak means that the point is greater than 10 points and before and after and a valley is less than 10 points before and after. Additionally, I worked on setting up the Arduino breadboard.

#### Bernadette A Milestone 
For this milestone I mainly worked on creating the lesson plan and powerpoint presentation. I did some research on middle school lesson plans and then I compiled this information in addition to some basic coding techniques to create a powerpoint that the students will understand. Also, I reviewed slides from EGR 105 involving data types and for loops to help come up with ideas for how to teach these concepts to middle schoolers. Lastly, I worked on fixing our Arduino board code to get it to output data that was accurate. This involved a lot of trial and error. I changed how the peaks were being counted and I changed our BPM calculation and ended up getting more accurate results. 

#### Jad C Milestone

I mainly worked on the code that would calculate SpO2 and heart rate from sensor data. First, I wrote a python function that processed the infrared and red LED signal peaks and valleys to compute R. Then I determined the ration (R) between them and used that to estimate the SpO2 data. Additonaly, I included a validity check to ensure that the data given contained enough peaks and valleys for the measuresments to be accurate. Lastly, I tested the function after my team determined the IR and Red data and updated my code with those peaks and valleys.

#### Jad B Milestone
The R, SpO2 and heart rate are calculated and printed with clear labels as it is mentioned in the role description. I used a validity test that will only show these values when there are at least five good peaks being gathered to avoid erroneous premature results such as SpO2 = 0%. The calculation of R and BPM is done based on the average of five or more peaks to meet the specification. Each time a new period of data is given, the main() function is to execute, therefore, the calculations made are updated with each new cycle.

#### Jad A Milestone
In the A Milestone, I worked on making our PulseOx project more understandable to the instructors and non-technical users through its clarity, structure, and documentation. I assisted in the arrangement of the repository according to the necessary file structure, updated the READMe to provide a clear description of the background science, system functionality, how to use it, and the testing procedure, and I made sure that our AI use statement was consistent with the course policy. I also checked and commented on the important parts of the code to make it easier to read and provided the rationale of signal processing and heart-rate/SpO2 calculations. In the process, I developed my skills in conveying technical concepts in a clear manner, documenting engineering projects in a professional way and presenting code and materials to the outside world as opposed to our immediate team.

#### Sydney C Milestone
For this milestone, I learned how to use Arduino and TinkerCAD to build and simulate the pulse oximeter circuit. I set up the LEDs, sensor, and Arduino, and got the code working so it switches between the red and IR LEDs while reading data from the light sensor.

I also learned how to run my teammates’ Python programs, connect everyone’s code together, and debug parts of the code. We tested how to input the sample data files and saw the outputs for SpO₂ and heart rate. The program prints the calculated values if the data is good, or says it’s invalid if not.

#### Sydney B Bilestone
My role in this milestone was to collect the IR and RED sensor data and make sure the readings were good enough before doing any SpO₂ or BPM calculations. I had to make sure we got at least four valid samples and average each reading over about 20 ms to reduce noise. After collecting the data from the Arduino Serial Monitor, I copied it into a text file and wrote a Python script that could read the file, pull out the IR, RED, SpO₂, and BPM values, and plot the SpO₂ and BPM over time. Overall, my part was basically gathering the data, cleaning it up, and getting it to display in a way that made it easier to understand.

#### Sydney A Milestone
My primary contribution to this milestone was improving code readability by adding clear comments, consistent formatting, and descriptive variable names. These changes make the program easier to understand, explain, debug, and reuse, especially for beginners such as middle school students in a Duke Ignite learning environment.
In the process of adding the comments, I gained a better understanding for what each line of code was responsible for. This was especially valuable for the code that my teammates wrote, as I was better understand their line of reasoning when approaching this project. With code, there are many different ways to acheive a goal, and being able to think of the different angles to approach a problem is not only important as a coder, but also an engineer.

## Usage
![Schematic View of Arduino Baord](SchematicView.png "Schematic View of Arduino Board")
![Assembly of Arduino Board](ArduinoBoard.png "Arduino Board")

To run our program, on python main.py takes in time data in a list and ir and red sensor data also in a list. It then returns, the SPO2 and the heartrate as a tuple. 

To run our program on an Arduino, all you have to do is download our code and plug in our arduino board into your computer. Once plugged in, place your finger in between the serial monitor and red and ir lights, and wait for the serial monitor to output the SPO2 and heartrate. 

The plotting component of our project is handled in plot_data.py, which reads the saved Arduino Serial Monitor output and visualizes SpO₂ (%) and heart rate (bpm) over time.

**Preparing the Data File**

Open the Arduino Serial Monitor while the device is running.
Allow the PulseOx system to collect readings for a period of time.
Copy all text from the Serial Monitor and paste it into a file named:
pulseox_data.txt

Place this file in the same directory as plot_data.py.

**Running the Visualization Script**

To generate the plots, run the Python script from the command line:
python3 plot_data.py

The script will read and parse the exported Serial Monitor data,
extract the SpO₂ and bpm values,
create two subplots showing SpO₂ (%) and heart rate (bpm) over time,
display the plots in a pop-up window, and save the generated figure if that feature is enabled

**User Interaction**

The plotting script does not require additional user input once it starts running. The user only needs to
provide a correctly formatted pulseox_data.txt file,
run the script using the command above,
and view the generated plots.


## Testing
To test our code for the B milestone, we placed our finger into the pulse oximeter and examined the data it was outputting. We noticed that the SPO2 values seemed to be correct initially and then they started to produce unrealistic values such as -300% and 102%. Our BPM is outputting, infinity or zero. We think that there is an issue with how the code handles a new sample. Eventually after a lot of debugging, we got our SPO2 values to be between 85% and 100% regularly and we got our BPM to be accurate. 

Additionally, we tested our values by comparing them to a real-life pulse oximeter. The actual pulse oximeter always output higher values than our arduino board. We hope to fix our SPO2 and BPM in the future. 

Another way we tested specific functions, was we added a test case in Arduino. The test case was a list of IR peaks and valleys and Red peaks and valleys from the C Milestone. We then tested to see if the Spcalc was the same and it was. This signified that the sp02 function was working properly. 

Our code outputs values that seem relavitevly accurate. However, there were some large fluctations in between readings specifically involving heart rate. To smooth out the fluctuations, we made our code take an average of 12 periods and output that data. 

Link to Arduino Board Demonstration B Milestone: <https://warpwire.duke.edu/w/NSIJAA/>


For the C Milestone, we tested our code with the data given to us in the data.cms.py file. We ran the code with the time_1_ms, ir_1, and red_1 in addition to running the code with time_2_ms, ir_2, and red_2. To check if what our function was returning was correct, I estimated the peaks and valleys graphically with the graphs provided and then cross checked the rough values with the values our function was returning. Another way to check our cases was to see if the list of peaks and valleys had the right number of points, and they did for both the first and second data sets for both red and ir. I also calculated the heart rate and SPO2 value by hand for the ir_1 and red_1, and they matched the calculated value. We are not 100% certain that this is the correct heart rate and SPO2 value, but it should line up relatively closely. In Phase 2, we hope to find a better way to verify that our function is returning the proper heart rate and SPO2 value. 

One thing we noticed while testing was that our SPO2 calculation was originally incorrect. It was displaying a value >100% which is not possible. After looking at the calculation code more in depth we determined that there was a small error that we easily fixed. 

To run the test cases, you need the data from data.cms.py and an interval. For the data with time_1_ms, the interval is 730, and for the data with time_2_ms, the interval is 430. 

## Roadmap

### A Milestone Revisions
For the A milestone revisions, our group worked mainly on reformating our information. We uploaded the powerpoint into our repository and changed the lesson plan into a pdf. Additionally, we added the answer key to the fill in the blank code. 
### B Milestone Revisions 
By 12/2, our group is still working through our B milestone revisions. Our Arduino Code is not outputting the correct SPO2 and BPM. Other revisions including making our AI use statement clearer, adding more docstrings, and adding more detail to our readme. We fixed all of our revisions other than the Arduino code. We have been actively debugging it, but it still is not producing correct data. 

By 12/9, our group finished revising our Arduino code and the code outputs accurate values. 

### C Milestone Revisions
Our functions from the C Milestone initially were returning an SPO2 value that was too low for the second data set. I realized that this was likely because to calculate SPO2 I used the absolute max. I switched to the average of the peaks and the average of the valleys. This increased the SPO2 to be within experimental error. 

Additionally, initially the ir and red peak and valley finding functions required an interval (the time it takes to get to the average value twice). I visually estimated this interval. After translating some of the original code to Arduino, I realized that finding this interval was not feasible with realworld data, therefore I altered the code to say that a peak is a point that is greater than 10 points before and after, and a valley is less than 10 points before and after. This outputed very similar results to the prior functions, but it was much easier to translate into Arduino.
## Important Information for C Milestone
Link to tinkercad simulation:<https://www.tinkercad.com/things/1po8mhyGH8K-pulse-ox/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard&sharecode=wAJScYtuFuK0lP9Q5I1MCP-f-150HWqR80kMAPzmX44>

## Authors and Acknowledgment

We would like to thank Professor Lipp for her guidance and expertise. She gave us the tools necessary to write the code and helped us along the way. 

We would like to thank Annika for helping debug the code. Annika helped us figure out why our code was not working properly and helped guide us to produce better code that works for all the data sets.

We would like to thank our TA's for helping answer our conceptual questions and for helping us plan out our milestone.


Lastly, we would like thank our team Bernadette, Jad, and Sydney for their hard work and dedication. We all worked together to debug code. 

## AI Use Statement 
AI was used to answer conceptual questions on Arduino syntax and wiring a breadboard. For example, I asked chatGPT how to format loops in Arduino. Additionally, AI was used to double check if a concept was middle school friendly. Often, we asked chatGPT for how to explain a certain part of coding to a middle schooler so that they can clearly understand. 



# Pulse Ox Milestone D

## Microcontrollers
A *microcontroller* is essentially a small computer on a single chip. It is designed to manage specific tasks within an embedded system without requiring a complex operating system. They contain a processor core, random-access memory, and electrically erasable programmable read-only memory. They integrate processing memory and input/output peripherals (ie, timers, analog-to-digital converters, and counters) into an efficient and relatively cheap system. They work well for applications requiring real-time signal processing, like the PulseOx. They are ideal for battery-operated consumer electronics that require low power. Some examples of microcontrollers include:

1. Smartphones
2. Washing machines 
3. Implantable medical devices 

Microcontrollers tend to be smaller, are cheaper, and use less power than a computer. Microcontrollers also normally run only a single program, whereas a computer runs a full operating system. Microcontrollers are built for specific tasks, whereas a computer has a more general purpose. Additionally, in computers, the CPU is seperate from the memory, wheras on a microcontroller, the CPU, memory, and any peripherals are on a single chip. 

### Arduino
The *Arduino programming language* is based on the C/C++ language, but is designed to be easier to use. The Integrated Development Environment is the software used to write code for Arduino. Every line must end with a semicolon, conditionals, loops, and functions are enclosed in {}, and comments start with a //. It takes booleans, integers, double (decimal number), float, char (a single character), and strings (a sequence of characters). Loops in the programming language are the same as loops in Python. Functions, however, are in a different format. When writing the function, you write the return type, then the function name, and then the parameters with no semicolon at the end. 

An *Arduino sketch* is the name that Arduino uses for a program. It is the unit of code that runs on an Arduino board. Sketches have a .ino extension. Each sketch has to be saved in its own folder. All sketches are saved in a sketchbook folder, which is stored in the system’s document directory. The two main functions are setup and loop. The setup function is only called once, and it is often used to set pin modes. The loop function is called repeatedly and contains most sketches. 

*digitalRead()*-reads the value from a specified digital pin, either HIGH or LOW. The pin is the Arduino pin number you want to read. If the pin is not connected to anything, it may return high or low. 

*digitalWrite()*-writes a high or low value to a digital pin. If the pin has been configured as an output with pinMode(), the voltage will be set to 5V for high and 0V for Low. If the pin is not set as an output and connects to an LED, it will likely appear dim. It is written as digitalWrite(pin, value). For example, digitalWrite(13, HIGH). 

*pinMode()*-configures the pin to behave as either an input or an output. It is written as pinMode(pin, mode). The function returns nothing. Input pins make small demands on the circuit that require little current to move the input pin from one state to another. Output pins provide a substantial amount of current to other circuits. 

Digital read reads the current state, and digital write actually sets the state to send output and control components. Digital write actually applies the voltage. These functions are useful as they give the programmer direct control over the hardware pins. With these functions, Arduino can sense, decide, and act, which is incredibly useful in projects involving electronics, like the pulse oximeter project. 

Arduino must be connected to the PC to upload a program, but afterward, it does not need to be connected to a computer in order to run. 

*Serial data communication* is the process of sending or receiving information between data processing equipment, one bit at a time. Serial data communication between a computer and a microchip involves sending data one bit at a time over a single communication line or bus, along with a shared ground (connection point). 

## Breadboarding
*Breadboards* function by using a grid of holes that are connected by metal strips inside the board. These metal strips are hidden and allow for electrical connections to be made when components are plugged/inserted into the holes. Using these connections, a current is able to flow between components, which then forms a circuit. 

The *Anode* is the positive lead and is the longer leg on an LED. The Anode should be connected to the positive terminal of the power source. On the other hand, the *Cathode* is the negative lead and is the shorter leg. The cathode should be connected to the ground/negative terminal of the power source. 

The Arduino interacts with external outputs by sending electrical signals, either on/off or variable voltage(analog), via its pins to be able to control LEDs, motors, or other devices. Also, Arduino can communicate using UART, SPI, and I2C to send commands or readings to different components. 

The GND pins are used to ground the circuit. The VIN pins and the +5V and +3.3 V pins are needed to apply the voltage. 

## Pulse Oximeter

A *pulse oximeter* gives a fast, non-invasive estimation of how much hemoglobin in the body is saturated with oxygen. It works by measuring the absorption of light and the light emission of two different types of hemoglobin: taut(T) and relaxed (R). *Taut Hemoglobin* or *T Hemoglobin* is the hemoglobin in a deoxygenated state, and *Relaxed Hemoglobin* or *R Hemoglobin* is the hemoglobin in an oxygenated state. 

*Blood Oxygen Saturation (SpO2)* is the percentage of hemoglobin in the body that is carrying oxygen. It is important because it tells medical professionals how well the tissues and organs of the body are being supplied with oxygen. 
Blood Oxygen Saturation is calculated by the ratio of T hemoglobin to R hemoglobin. The formula follows: Hb[O2]/(Hb[O2]+[Hb]).

*Heart Rate* is the number of times the heart beats in one minute. Heart rate is an indicator of overall health, and an abnormal or unhealthy heart rate can point to larger and more grave health issues. 
Heart rate is calculated by counting the number of times the heart beats in a given amount of time (ex: 15 seconds) and multiplying that amount of time by a number that yields 60 seconds (ex: 15x4=60). The formula follows: (number of beats in 15 seconds)x4.
Heart rate can also be calculated by analyzing IR Resistances (in Ohms) and times (in milliseconds). IR stands for *infrared light*, and resistances refer to how the phototransistor's electrical resistance changes in response to variations in the amount of infrared light it detects. As blood volume fluctuates with each heartbeat, the phototransistor's resistance changes over a span of time (in milliseconds), which is then converted into a measurable electrical signal to track pulse rate.

## Glossary
**Microcontroller**- a small computer on a single chip designed to manage specific tasks within an embedded system without requiring a complex operating system

**Arduino Programming Language**- a programming language based on C and C++

**Arduino Sketch**- name that Arduino uses for a program. It is the unit of code that runs on an Arduino board

**Serial Data Communication**- the process of sending or receiving information between data processing equipment, one bit at a time

**digitalRead()**-reads the value from a specified digital pin, either HIGH or LOW. The pin is the Arduino pin number you want to read. If the pin is not connected to anything, it may return high or low

**digitalWrite()**-writes a high or low value to a digital pin. If the pin has been configured as an output with pinMode(), the voltage will be set to 5V for high and 0V for Low. If the pin is not set as an output and connects to an LED, it will likely appear dim. It is written as digitalWrite(pin, value). For example, digitalWrite(13, HIGH)

**pinMode()**-configures the pin to behave as either an input or an output. It is written as pinMode(pin, mode). The function returns nothing. Input pins make small demands on the circuit that require little current to move the input pin from one state to another. Output pins provide a substantial amount of current to other circuits

**Breadboard**- a board for making an experimental model of an electric circuit

**Anode**-the positive lead, and is the longer leg on an LED

**Cathode**- the negative lead, and is the shorter leg on an LED

**Pulse Oximeter**- painless, non-invasive test that measures the percentage of oxygen in your blood, known as your oxygen saturation level (SpO2)


## Resources

<https://www.instructables.com/Photoplethysmography-IR-Heart-Rate-Monitor/>

<https://aklectures.com/lecture/myoglobin-and-hemoglobin/t-state-and-r-state-of-hemoglobin>

<https://www.ibm.com/think/topics/microcontroller>

<https://en.wikipedia.org/wiki/Microcontroller#:~:text=Microcontrollers%20are%20used%20in%20automatically,toys%2C%20and%20other%20embedded%20systems.>

<http://openbooks.library.umass.edu/funee/chapter/9-1/>

<https://manual.eg.poly.edu/index.php/Arduino_Coding_Guide>

<https://support.arduino.cc/hc/en-us/articles/4415103213714-Find-sketches-libraries-board-cores-and-other-files-on-your-computer>

<https://docs.arduino.cc/learn/programming/functions/>

<https://docs.arduino.cc/language-reference/en/functions/digital-io/pinMode/>

<https://diazoniclabs.medium.com/serial-communication-in-arduino-uno-2f6c57a8589f>

<https://roboticsbackend.com/arduino-uno-pins-a-complete-practical-guide/#:~:text=one%20by%20one.-,Ground%20pins,the%20ground%20and%20another%20point>

<https://www.build-electronic-circuits.com/breadboard/>

<https://education.sakshi.com/en/ece/study-material/embedded-systems/interfacing-input-and-output-arduino-uno-board-44646>