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

print(peakfinderir(time_1_ms, ir_1, 730))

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

print(peakfinderred(time_1_ms, red_1, 730))

def main(redmin, redmax, irmin, irmax):
    def validset(redmin, redmax, irmin, irmax):
        valid=None
        if len(redmin)>=5:
            valid==True
        else:
            valid==False
            return valid
        if len(redmax)>=5:
            valid==True
        else:
            valid==False
            return valid
        if len(irmin)>=5:
            valid==True
        else:
            valid==False
            return valid
        if len(irmax)>=5:
            valid==True
        else:
            valid==False
            return valid
    def spcalc(redmin, redmax, irmin, irmax):
        overallredmax=max(redmax)
        overallredmin=min(redmax)
        overallirmax=max(irmax)
        overallirmin=min(irmin)
        num=(overallredmax-overallredmin)/(overallredmin)
        den=(overallirmax-overallirmin)/overallirmin
        R=num/den
        SPO2=110-25*R
        return(SPO2)
        print(SPO2)
if __name__ == '__main__':
    main()


