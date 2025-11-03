from data_cms import *
def peakfinderir(time, points, interval):
    truepeaksir=[]
    truevalleysir=[]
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
        truepeaksir.append(max(intervalvalues))
        if g==len(time):
            break
        truevalleysir.append(min(intervalvalues))
    return(truepeaksir, truevalleysir)
print(peakfinderir(time_2_ms, ir_2, 430))