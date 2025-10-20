
def peak_finder(ir_1):
    peaks=[]
    for point in ir_1:
        if point>[ir_1[point-1]] and point>[ir_1[point+1]]:
            peaks+=ir_1[point]
        else: 
            peaks+=0
    return(peaks)
print()
