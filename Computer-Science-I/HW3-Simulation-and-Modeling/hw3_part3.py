# -*- coding: utf-8 -*-
"""
Created on Thu Oct  6 00:33:21 2022

@author: roec3
"""
#imports
import math

#definitions
def find_next(bears, berries, tourists):
    bears_next = math.floor(berries/(50*(bears+1)) + bears*0.60 - (math.log(1+tourists,10)*0.1))
    berries_next = (berries*1.5) - (bears+1)*(berries/14) - (math.log(1+tourists,10)*0.05)
    if bears_next < 4 or bears_next > 15:
        tourists_next = 0
    else:
        if bears_next <= 10:
            tourists_next = bears_next*10000
        else:
            tourists_next = bears_next*10000 + (bears_next-10)*10000
    return (bears_next, berries_next, tourists_next)

def space(word):
    num = 10-len(str(word))
    return num

#other variables
years = 0
bearsA = []
berriesA = []
touristsA = []  

#inputs and immediate prints
bears_initial = int(input("Number of bears => "))
print(bears_initial)
berries_initial = input("Size of berry area => ")
print(berries_initial)
berries_initial = float(berries_initial)

#calculate tourists
if bears_initial < 4 or bears_initial > 15:
    tourists_initial = 0
else:
    if bears_initial <= 10:
        tourists_initial = bears_initial*10000
    else:
        tourists_initial = bears_initial*10000 + (bears_initial-10)*10000

#other variables again
bears = bears_initial
berries = berries_initial
tourists = tourists_initial

#initial print
print("Year      Bears     Berry     Tourists")

#while statement for 10 rounds
while years < 10:
    #check if any is less than 0
    if bears < 0:
        bears = 0
    if berries < 0:
        berries = 0
    if tourists < 0:
        tourists = 0
        
    #store in a list
    bearsA.append(bears)
    berriesA.append(round(berries*10)/10)
    touristsA.append(tourists)
    
    #print line
    print(str(years+1)+" "*space(years+1)+str(math.floor(bears))+" "*space(math.floor(bears))+"{:.1f}".format(berries)+" "*space(round(berries*10)/10)+str(tourists))
    nex = find_next(bears, berries, tourists)
    bears = nex[0]
    berries = nex[1]
    tourists = nex[2]
    years = years + 1

#print min and max
print("\nMin:      {}".format(min(bearsA))+" "*space(min(bearsA))+"{:.1f}".format(min(berriesA))+" "*space(min(berriesA))+"{}".format(min(touristsA)))
print("Max:      {}".format(max(bearsA))+" "*space(max(bearsA))+"{:.1f}".format(max(berriesA))+" "*space(max(berriesA))+"{}".format(max(touristsA)))