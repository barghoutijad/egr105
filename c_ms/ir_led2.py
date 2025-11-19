from data_cms import *
import statistics
"""This function takes in a set of ir points and compares the points to each to determine the peaks and valleys, it intakes a list of floats and returns a tuple of peaks and valley floats"""
import matplotlib.pyplot as plt

def peakfinderir2(time, points):
    ## Create en empty list for peaks and valleys
    peaks = []
    valleys = []
    peaktime=[]
    valleytime=[]
    ## G is the number of points that a peak or valley is compared to
    g = 10
    ## Iterate from 10, to the length-10
    for i in range(g, len(points) - g): 
        ##ispeaks is True and is Valleys is true initially
        isvalleys=True
        ispeaks=True
        ## If i is greater than 10 points after and before its a peak, if not is peak is false
        for j in range(1,10):
            if points[i]<points[i-j]:
                ispeaks=False
                break
            if points[i]<points[i+j]:
                ispeaks=False
                break
        if ispeaks==True:
            peaks.append(points[i])
            peaktime.append(time[i])

        ## If i is less than 10 points after and before its a valley, if not is valley is false
        for h in range(1,11):
            if points[i]>points[i-h]:
                isvalleys=False
                break
            if points[i]>points[i+h]:
                isvalleys=False
                break
        if isvalleys==True:
            valleys.append(points[i])
            valleytime.append(time[i])
    ##Checks if there is a peak within first 10 data points
    initialpeak=points[0]
    index=0
    upperbound=.005*statistics.mean(peaks)+statistics.mean(peaks)
    lowerbound=-.005*statistics.mean(peaks)+statistics.mean(peaks)
    for k in range(1,g+1):
        if points[k]>points[k-1]:
            index=k
    if upperbound>=points[k]>=lowerbound:
        peaks.append(points[index])
        peaktime.append(time[index])
    fig, axs=plt.subplots(1,1)
    axs.plot(time, points)
    axs.plot(peaktime, peaks)
    plt.show()
    return peaks, valleys

def main():
    peaks, valleys= peakfinderir2(time_1_ms, ir_1)
    return len(peaks), len(valleys)
if __name__=='__main__':
    print(main())


