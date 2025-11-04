from data_cms import *
import calcs
import ir_led
import red_led


def main(time, redpoints, irpoints, interval):
    redmax, redmin=red_led.peakfinderred(time, redpoints, interval)
    irmax, irmin=ir_led.peakfinderir(time, irpoints, interval)
    if calcs.validset(redmin, redmax, irmin, irmax)!=False:
        S=calcs.spcalc(redmin, redmax, irmin, irmax)
        Rate=calcs.heartrate(redmin,redmax,irmin, irmax, time)
    else:
        pass
    return redmax, redmin, irmax, irmin, S, Rate

if __name__ == '__main__':
    main(time_2_ms, red_2, ir_2, 430)
    print(main(time_2_ms, red_2, ir_2, 430))
    main(time_1_ms, red_1, ir_1, 730)
    print(main(time_1_ms, red_1, ir_1, 730))


