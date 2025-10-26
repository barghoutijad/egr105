from data_cms import *
def peakfinder(time, points, interval):
    truepeaks=[]
    truevalleys=[]
    i=0
    overallmax=max(points)
    overallmin=min(points)
    threshold1=overallmax*.1
    threshold2=overallmin*.1
    bound1=overallmax-threshold1
    bound2=overallmin+threshold2
    while i<(len(time)-1):
        intervalvalues=[]
        intervaltimevalues=[]
        g=i+1
        while g<(len(time)) and time[g]-time[i]<interval:
            intervalvalues.append(points[g])
            intervaltimevalues.append(time[g])
            g+=1
        i=g
        if g==len(time):
            break
        intervalmax=max(intervalvalues)
        intervalmin=min(intervalvalues)
        if bound1<=intervalmax<=overallmax:
            truepeaks.append(max(intervalvalues))
        if overallmin<=intervalmin<=bound2:
            truevalleys.append(min(intervalvalues))
        else:
            pass
    return(truepeaks, truevalleys)

print(peakfinder(time_1_ms, red_1, 730))