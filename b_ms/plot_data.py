import matplotlib.pyplot as plt

def parse_pulseox_file(filename): 
    ''' This function takes in data from a file, it reads the file if the line starts with IR, and adds the data in the line into a list 
    These lists are then returned to be graphed 
    '''
    IR = []
    RED = []
    SpO2 = []
    BPM = []

    with open(filename, 'r') as file:
        for line in file:
            if "IR:" in line:
                parts = line.replace(",", "").split()
                IR.append(float(parts[1]))
                RED.append(float(parts[3]))
                SpO2.append(float(parts[5]))
                BPM.append(float(parts[7]))

    return IR, RED, SpO2, BPM

# Read data from text file exported from Serial Monitor
IR, RED, SpO2, BPM = parse_pulseox_file("pulseox_data.txt")

samples = list(range(1, len(IR) + 1))

# Plotting
plt.figure(figsize=(10, 8))

plt.subplot(2, 1, 1)
plt.plot(samples, SpO2)
plt.title("SpO2 Over Time")
plt.xlabel("Sample Number")
plt.ylabel("SpO2 (%)")
plt.grid(True)

plt.subplot(2, 1, 2)
plt.plot(samples, BPM)
plt.title("BPM Over Time")
plt.xlabel("Sample Number")
plt.ylabel("Beats Per Minute")
plt.grid(True)

plt.tight_layout()
plt.savefig("BMilestonePlots.png")
plt.show()

