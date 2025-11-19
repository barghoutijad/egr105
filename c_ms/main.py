from data_cms import *
import calcs as calcs
import ir_led2 as ir_led2
import red_led2 as red_led2
"""This function takes in a list of time, a list of red points, and a list of ir points, it retuns the SPO2 and heart rate as a tuple"""
def main(time, redpoints, irpoints):
    redmax, redmin=red_led2.peakfinderred2(redpoints)
    irmax, irmin=ir_led2.peakfinderir2(irpoints)
    if calcs.validset(redmin, redmax, irmin, irmax)!=False:
        S=calcs.spcalc(redmin, redmax, irmin, irmax)
        Rate=calcs.heartrate(redmin,redmax,irmin, irmax, time)
    else:
        pass
    return redmax, redmin, irmax, irmin, S, Rate

if __name__ == '__main__':
    main(time_2_ms, red_2, ir_2)
    print(main(time_2_ms, red_2, ir_2))
    main(time_1_ms, red_1, ir_1)
    print(main(time_1_ms, red_1, ir_1))



