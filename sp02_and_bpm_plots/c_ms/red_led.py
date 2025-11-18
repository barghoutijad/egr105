from sp02_and_bpm_plots.c_ms.data_cms import *
def peakfinderred(time, points, interval):
    truepeaksred=[]
    truevalleysred=[]
    i=0
    overallmax=max(points)
    overallmin=min(points)
    while i<(len(time)-1):
        intervalvalues=[]
        intervaltimevalues=[]
        g=i+1
        while g<(len(time)) and time[g]-time[i]<interval:
            intervalvalues.append(points[g])
            intervaltimevalues.append(time[g])
            g+=1
        i=g
        truepeaksred.append(max(intervalvalues))
        if g==len(time):
            break
        truevalleysred.append(min(intervalvalues))
    return(truepeaksred, truevalleysred)

print(peakfinderred(time_2_ms, red_2, 430))