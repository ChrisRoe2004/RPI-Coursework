# -*- coding: utf-8 -*-
"""
Created on Thu Oct 13 13:25:09 2022

@author: roec3
"""

#imports
import hw4_util

#variables
score = 0
length = 0
case = 0
digits = 0
p1 = 0
p2 = 0
NYLicence = 0
common = 0
countL = 0
countU = 0
countD = 0
count = 0
passwords = hw4_util.part1_get_top()

#input varaibles and immeidate print
password = input("Enter a password => ")
print(password)

#length checker
if len(password) > 10:
    length = 3
elif len(password) >= 8:
    length = 2
elif len(password) >= 6:
    length = 1
    
#lower, upper, and digit counters
while count < len(password):
    if password[count].islower():
        countL += 1
    elif password[count].isupper():
        countU += 1
    elif password[count].isdigit():
        countD += 1
    count = count + 1
    
#reset count
count = 0

#NY License checker
while count < len(password):
    if len(password) - count < 7:
        break
    if password[count].islower() or password[count].isupper():
        if password[count+1].islower() or password[count+1].isupper():
            if password[count+2].islower() or password[count+2].isupper():
                if password[count+3].isdigit() and password[count+4].isdigit() and password[count+5].isdigit() and password[count+6].isdigit():
                    NYLicence = -2
    count = count + 1
    
#upper, lower, and digit, checkers
if countL >= 2 and countU >= 2:
    case = 2
elif countL >=1 and countU >= 1:
    case = 1
if countD >= 2:
    digits = 2
elif countD >= 1:
    digits = 1
    
#special character checker
if password.count("!")>=1 or password.count("@")>=1 or password.count("#")>=1 or password.count("$")>=1:
    p1 += 1
if password.count("%")>=1 or password.count("^")>=1 or password.count("&")>=1 or password.count("*")>=1:
    p2 += 1
    
#common password checker
for x in passwords:
    if password.lower() == x:
        common = -3
        
#print statements
if length != 0:
    print("Length: +{}".format(length))
if case != 0:
    print("Cases: +{}".format(case))
if digits != 0:
    print("Digits: +{}".format(digits))
if p1 != 0:
    print("!@#$: +{}".format(p1))
if p2 != 0:
    print("%^&*: +{}".format(p2))
if NYLicence != 0:
    print("License: {}".format(NYLicence))
if common != 0:
    print("Common: {}".format(common))
    
#score calculator
score = length + case + digits + p1 + p2 + NYLicence + common

#more print statements
print("Combined score: {}".format(score))
if score >= 7:
    print("Password is excellent")
elif score >= 5:
    print("Password is good")
elif score >= 3:
    print("Password is fair")
elif score >= 1:
    print("Password is poor")
elif score <= 0:
    print("Password is rejected")