#Calculates Sp02 and heart rate, and checks if data set is valid
def analyze_data(ir_min, ir_max, red_min, red_max):

    #  Step 1: Check dataset validity 
    valid_dataset = (
        len(ir_min) >= 5 and len(ir_max) >= 5 and
        len(red_min) >= 5 and len(red_max) >= 5
    )

    if not valid_dataset:
        return (None, None, False)

    #  Step 2: Calculate average AC (peak-to-valley) and DC (mean) components 
    # AC = max - min 
    # DC = average of signal 
    ir_ac = sum([(ir_max[i] - ir_min[i]) for i in range(min(len(ir_max), ir_min))]) / len(ir_max)
    red_ac = sum([(red_max[i] - red_min[i]) for i in range(min(len(red_max), red_min))]) / len(red_max)
   
    ir_dc = sum((ir_min + ir_max))/ len(ir_max + ir_min)
    red_dc = sum((red_max + red_min))/ len(red_max + red_min)
    # Step 3: Calculate R value
    # R = (AC_red / DC_red) / (AC_ir / DC_ir)
    R = (red_ac/ red_dc ) / (ir_ac/ ir_dc)

    #  Step 4: Calculate SpO2 using the standard empirical formula 
     # SpO2 = 110 - 25 * R
    spo2 = 110 - 25 * R

    # Step 5: Estimate heart rate (bpm) 
    heart_rate = len(ir_max) * 12
    
    return(round(spo2, 2), round(heart_rate, 1), True)


# --- Example test run ---
if __name__ == "__main__":
    ir_max = [20229.261, 20239.3684, 20264.5608, 20246.0329, 20232.7577, 20223.5485, 20241.2171, 20214.2377, 20174.9115, 20180.2148, 20179.1558, 20194.2047]
    ir_min = [19990.4222, 20009.9763, 20003.0825, 20019.2281, 19985.6693, 19989.7667, 19981.9806, 19961.1351, 19955.9076, 19964.6239, 19966.5135]
    red_max = [22163.1084, 22142.4931, 22180.4186, 22167.7092, 22180.8843, 22145.9382, 22157.1435, 22159.0938, 22105.5245, 22105.7938, 22100.9574, 22123.6031]
    red_min = [21980.2604, 21999.001, 22005.0771, 21975.0919, 21982.4018, 21987.15001, 21964.4666, 21932.3981, 21921.1815, 21926.8996, 21927.5147]

    spo2, bpm, valid = analyze_data(ir_min, ir_max, red_min, red_max)

    print(f"Valid Data: {valid}")
    print(f"SpO2: {spo2}%")
    print(f"Heart Rate: {bpm} bpm")
