from sp02_and_bpm_plots.c_ms.data_cms import *

def peakfinderred2(time, points):
    peaks = []
    valleys = []
    g = 10

    for i in range(g, len(points) - g):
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


import matplotlib.pyplot as plt

def main():
    peaks = peakfinderred2(time_1_ms, ir_1)
    return peaks

print(main())
