from data_cms import *
import statistics
##This function determines if there are enough peaks and valleys to calculate the data
def validset(redmin, redmax, irmin, irmax):
  valid_dataset = ( 
        len(irmin) >= 5 and len(irmax) >= 5 and
        len(redmin) >= 5 and len(redmax) >= 5
  )
  return valid_dataset
##This function determines the spO2
def spcalc(redmin, redmax, irmin, irmax):
    num=0
    den=0
    S=0
    avgredmax=statistics.mean(redmax)
    avgredmin=statistics.mean(redmin)
    avgirmax=statistics.mean(irmax)
    avgirmin=statistics.mean(irmin)
    num=(avgredmax-avgredmin)/(avgredmin)
    den=(avgirmax-avgirmin)/avgirmin
    R=num/den
    S=110-25*R
    return(S)
##This function determiens the heart rate, 
def heartrate(redmin, redmax, irmin, irmax, time):
    num_peaks = len(redmax)

    if num_peaks < 5:
        return None

    peak_times = time[:num_peaks]
    intervals = []
    for i in range (1, len(peak_times)):
        intervals.append(peak_times [i]- peak_times[i-1])
    
    avg_interval = statistics.mean(intervals)
    Rate = 1440 / avg_interval
    return Rate

def main(redmin, redmax, irmin, irmax, time):
    if not validset(redmin, redmax, irmin, irmax):
        print("Collecting data... waiting for at least 5 peaks")
        return None
    
    S = spcalc(redmin, redmax, irmin, irmax)
    Rate = heartrate(redmin,redmax,irmin, irmax, time)

    print("-- New Period --") 
    print("SpO2:", round(S, 2), "%")

    if Rate is not None:
        print("Heart Rate (BPM):", round(Rate, 1))
    else:
        print("Heart Rate: collecting...")

    print("-----------")
    return S, Rate

if __name__=='__main__':
    irmax=[20277.86, 20271.74, 20279.66, 20274.79, 20273.04, 20280.58, 20272.83]
    irmin=[19964.89, 19961.41, 19964.28, 19964.07, 19964.7, 19957.69]
    redmax=[22173.75, 22178.13, 22187.8, 22175.76, 22182.96, 22185.88, 22186.36]
    redmin=[22009.57, 21999.15, 22001.61, 22008.21, 22008.88, 22003.03]
    print(main(redmin, redmax, irmin, irmax, time_1_ms))

