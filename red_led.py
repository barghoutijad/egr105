from data_cms import *
def peakfinder(time, points, interval):
    truepeaks=[]
    truevalleys=[]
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
        truepeaks.append(max(intervalvalues))
        if g==len(time):
            break
        truevalleys.append(min(intervalvalues))
    return(truepeaks, truevalleys)

print(peakfinder(time_2_ms, red_2, 430))