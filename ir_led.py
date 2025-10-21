def peak_finder(time_1_ms, ir_1):
    peaks=[]
    peaktime=[]
    valleytime=[]
    valleys=[]
    for i in range(0,2):
        if ir_1[0]>ir_1[1]:
            peaks+=[0]
        else:
            valleys+=[0]
    for i in range(1, len(ir_1)):
        if ir_1[i]>ir_1[i-1] and ir_1[i]>ir_1[i+1]:
            peaks+=[ir_1[i]]
            time_1_ms=ir_1[i]
        elif ir_1[i]<ir_1[i-1] and ir_1[i]<ir_1[i+1]:
            valleys+=[ir_1[i]]
            valleytime=time_1_ms[i]
        else: 
            peaks=peaks
            peaktime=peaktime
            valleytime=valleytime
            valleys=valleys
    return(peaks)
print(peak_finder)

