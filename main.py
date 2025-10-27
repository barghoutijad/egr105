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
    return truepeaksir, truevalleysir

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
    return truepeaksred, truevalleysred

def validset(redmin, redmax, irmin, irmax):
  valid_dataset = (
        len(irmin) >= 5 and len(irmax) >= 5 and
        len(redmin) >= 5 and len(redmax) >= 5
  )
  if not valid_dataset:
        return False

def spcalc(redmin, redmax, irmin, irmax):
    num=0
    den=0
    S=0
    overallredmax=max(redmax)
    overallredmin=min(redmin)
    overallirmax=max(irmax)
    overallirmin=min(irmin)
    num=(overallredmax-overallredmin)/(overallredmin)
    den=(overallirmax-overallirmin)/overallirmin
    R=num/den
    S=110-25*R
    return(S)

def heartrate(redmin, redmax, irmin, irmax, time):
    heart_rate = len(irmax) * 12
    return heart_rate

def main(time, redpoints, irpoints, interval):
    redmax, redmin=peakfinderred(time, redpoints, interval)
    irmax, irmin=peakfinderir(time, irpoints, interval)
    if validset(redmin, redmax, irmin, irmax)!=False:
        S=spcalc(redmin, redmax, irmin, irmax)
        Rate=heartrate(redmin,redmax,irmin, irmax, time)
    else:
        pass
    return redmax, redmin, irmax, irmin, S, Rate

if __name__ == '__main__':
    main(time_2_ms, red_2, ir_2, 430)
    print(main(time_2_ms, red_2, ir_2, 430))
    main(time_1_ms, red_1, ir_1, 730)
    print(main(time_1_ms, red_1, ir_1, 730))


