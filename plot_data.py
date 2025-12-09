import matplotlib.pyplot as plt

import os

print("Working dir:", os.getcwd())
print("Files in this folder:", os.listdir())
def parse_pulseox_file(filename): 
    """This functiont takes in a filename, it reads the file line by line and parses the SPO2 and BPM, then based on the amount of values it associates each value to a sample, it then returns the SPO2 and BPM in a list, that is then plotted   """
    SpO2 = []
    BPM = []

    with open(filename, 'r') as file:
        for line in file:
            if "SpO2:" in line:                    
                parts = line.replace("%", "").replace("|", "").split()


                spo2_value = float(parts[1]) ##the value is the float of the string at index 
                bpm_value  = float(parts[3]) ##the value is the float of the strign at index 3

                SpO2.append(spo2_value) #Add it to list
                BPM.append(bpm_value) ##Add it to list 

    return SpO2, BPM

# Read the data
SpO2, BPM = parse_pulseox_file("pulseox_data.txt")

samples = list(range(1, len(SpO2) + 1)) ##Creates a list of samples

# Plotting 
fig,axis=plt.subplots(2, 1)
axis[0].plot(samples, SpO2)
axis[0].set(title=("SpO2 Over Time"))
axis[0].set(xlabel="Sample Number")
axis[0].set(ylabel=("SpO2 (%)"))

axis[1].plot(samples, BPM)
axis[1].set(title=("BPM Over Time"))
axis[1].set(xlabel=("Sample Number"))
axis[1].set(ylabel=("Beats Per Minute"))
plt.tight_layout(pad=2.0) ##Helps plot look cleaner without overlapping text 
plt.savefig("BMilestonePlotting")
plt.show()
