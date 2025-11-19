from data_cms import *
"""This function takes in a set of ir points and compares the points to each to determine the peaks and valleys, it intakes a list of floats and returns a tuple of peaks and valley floats"""
def peakfinderir2(points):
    ## Create en empty list for peaks and valleys
    peaks = []
    valleys = []
    ## G is the number of points that a peak or valley is compared to
    g = 10
    ## Iterate from 10, to the length-10
    for i in range(g, len(points) - g): 
        ##ispeaks is True and is Valleys is true initially
        isvalleys=True
        ispeaks=True
        ## If i is greater than 10 points after and before its a peak, if not is peak is false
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

    return peaks, valleys


def main():
    peaks, valleys= peakfinderir2(ir_2)
    return len(peaks), len(valleys)
if __name__=='__main__':
    print(main())


