# -*- coding: utf-8 -*-
"""
Description: A program that takes minutes, seconds, miles, and a target mile input and returns pace, mph, and the amount of time it will take to hit a target distance

@author: roec3
"""

#Takes user inputs and prints out the response
minutes2 = input("Minutes ==> ")
print(minutes2)
minutes = int(minutes2)
seconds2 = input("Seconds ==> ")
print(seconds2)
seconds = int(seconds2)
miles2 = input("Miles ==> ")
print(miles2)
miles = float(miles2)
target2 = input("Target Miles ==> ")
print(target2)
target = float(target2)

#calculations
totalSec = seconds + (minutes * 60)
hourConv = 3600/totalSec
mph = hourConv*miles
paceMin = (1/mph)*60
paceSec = (paceMin % 1) * 60
paceMinInt = int(paceMin)
paceSecInt = int(paceSec)
targetPace = paceSec + (paceMin*60)
targetMin = (target/mph)*60
targetSec = (targetMin % 1) * 60
targetMinInt = int(targetMin)
targetSecInt = int(targetSec)
target2 = '{0:.2f}'.format(target)

#print statements
print("\nPace is",paceMinInt,"minutes and",paceSecInt,"seconds per mile.")
print("Speed is {0:.2f} miles per hour.".format(mph))
print("Time to run the target distance of",target2,"miles is",targetMinInt,"minutes and",targetSecInt,"seconds.")