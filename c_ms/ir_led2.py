from data_cms import *

def peakfinderir2(time, points):
    ## Create en empty list for peaks and valleys
    peaks = []
    valleys = []
    ## G is the number of points that a peak or valley is compared to
    g = 10
    ## Iterate from 10, to the length-10
    for i in range(g, len(points) - g): 
        ## If i is greater than 10 points after and before its a peak
        if (
            points[i] > points[i-1] and
            points[i] > points[i-2] and
            points[i] > points[i-3] and
            points[i] > points[i-4] and
            points[i] > points[i-5] and
            points[i] > points[i-6] and
            points[i] > points[i-7] and
            points[i] > points[i-8] and
            points[i] > points[i-9] and
            points[i] > points[i-10] and
            points[i] > points[i+1] and
            points[i] > points[i+2] and
            points[i] > points[i+3] and
            points[i] > points[i+4] and
            points[i] > points[i+5] and
            points[i] > points[i+6] and
            points[i] > points[i+7] and
            points[i] > points[i+8] and
            points[i] > points[i+9] and
            points[i] > points[i+10]
        ):
            peaks.append(points[i])
         ## If i is less than 10 points after and before its a valley
        elif (
            points[i] < points[i-1] and
            points[i] < points[i-2] and
            points[i] < points[i-3] and
            points[i] < points[i-4] and
            points[i] < points[i-5] and
            points[i] < points[i-6] and
            points[i] < points[i-7] and
            points[i] < points[i-8] and
            points[i] < points[i-9] and
            points[i] < points[i-10] and
            points[i] < points[i+1] and
            points[i] < points[i+2] and
            points[i] < points[i+3] and
            points[i] < points[i+4] and
            points[i] < points[i+5] and
            points[i] < points[i+6] and
            points[i] < points[i+7] and
            points[i] < points[i+8] and
            points[i] < points[i+9] and
            points[i] < points[i+10]
        ):
            valleys.append(points[i])

    return peaks, valleys



def main():
    peaks = peakfinderir2(time_2_ms, ir_2)
    return peaks

print(main())

from data_cms import *

def peakfinderir2(time, points):
    ## Create en empty list for peaks and valleys
    peaks = []
    valleys = []
    ## G is the number of points that a peak or valley is compared to
    g = 10
    ## Iterate from 10, to the length-10
    for i in range(g, len(points) - g): 
        isvalleys=True
        ispeaks=True
        ## If i is greater than 10 points after and before its a peak
        for j in range(1,11):
            ispeaks=True
            if points[i]<points[i-j]:
                ispeaks=False
                break
            if points[i]<points[i+j]:
                ispeaks=False
                break
        if ispeaks==True:
            peaks.append(points[i])
        for h in range(1,11):
            if points[i]>points[i-h]:
                isvalleys=False
                break
            if points[i]>points[i+h]:
                isvalleys=False
                break
        if isvalleys==True:
            valleys.append(points[i])

    return peaks, valleys



def main():
    peaks = peakfinderir2(time_2_ms, ir_2)
    return peaks

print(main())

