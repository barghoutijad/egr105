from data_cms import *
irmax=[20277.86, 20271.74, 20279.66, 20274.79, 20273.04, 20280.58, 20272.83]
irmin=[19964.89, 19961.41, 19964.28, 19964.07, 19964.7, 19957.69]
redmax=[22173.75, 22178.13, 22187.8, 22175.76, 22182.96, 22185.88, 22186.36]
redmin=[22009.57, 21999.15, 22001.61, 22008.21, 22008.88, 22003.03]
def main(redmin, redmax, irmin, irmax, time):
    def validset(redmin, redmax, irmin, irmax):
        valid=None
        if len(redmin)>=5:
            valid=True
        else:
            valid=False
            return valid
        if len(redmax)>=5:
            valid=True
        else:
            valid=False
            return valid
        if len(irmin)>=5:
            valid=True
        else:
            valid=False
            return valid
        if len(irmax)>=5:
            valid=True
        else:
            valid=False
            return valid
    def spcalc(redmin, redmax, irmin, irmax):
        num=0
        den=0
        S=0
        overallredmax=max(redmax)
        overallredmin=min(redmax)
        overallirmax=max(irmax)
        overallirmin=min(irmin)
        num=(overallredmax-overallredmin)/(overallredmin)
        den=(overallirmax-overallirmin)/overallirmin
        R=num/den
        S=110-25*R
        return(S)
    return(spcalc(redmin, redmax, irmin, irmax))

if __name__ == '__main__':
    main(redmin,redmax,irmin,irmax, time_1_ms)
    print( main(redmin,redmax,irmin,irmax, time_1_ms))

def heartrate(redmin, redmax, irmin, irmax, time):
        for i in range(0,len(time)):
            if i<len(time):
                pass
            if i==len(time):
                totaltime=time[i]
            return totaltime
        Rate=len(redmax)/(totaltime)*60


