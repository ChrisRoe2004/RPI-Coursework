# -*- coding: utf-8 -*-
"""
Created on Thu Oct 13 13:47:47 2022

@author: roec3
"""

#imports
import hw4_util

#variables
check = 0
count = 0
count2 = 0
weekCheck = 0

#loop
while check == 0:
    
    #reset varaibles
    lis = ""
    count = 0
    count2 = 0
    weekCheck = 0
    
    #initial print
    print("...")
    
    #user input and immediate print
    index = int(input("Please enter the index for a week: "))
    print(index)
    
    #check if end
    if index < 0:
        break
    
    #get data
    data = hw4_util.part2_get_week(index)
    
    #check if data is valid
    if data == []:
        weekCheck = 1
    if weekCheck == 1:
        request = "sike lol"
        print("No data for that week")
    else:
        request = input("Request (daily, pct, quar, high): ")
        print(request)
        
    #first option
    if request.lower() == "daily":
        
        #get state and check if valid
        state = input("Enter the state: ")
        print(state)
        while count < 52:
            if state == data[count][0]:
                count2 += 1
            count += 1
        if count2 != 1:
            print("State {} not found".format(state))
        count = 0
        count2 = 0
        
        #get daily
        while count < len(data):
            if state == data[count][0]:
                pop = 100000/data[count][1]
                total = data[count][2] * pop + data[count][3] * pop + data[count][4] * pop + data[count][5] * pop + data[count][6] * pop + data[count][7] * pop + data[count][8] * pop
                casesPer100k = total/7
                print("Average daily positives per 100K population: {:.1f}".format(casesPer100k))
            count += 1
    #second option
    elif request.lower() == "pct":
        
        #get state and check if valid
        state = input("Enter the state: ")
        print(state)
        while count < 52:
            if state == data[count][0]:
                count2 += 1
            count += 1
        if count2 != 1:
            print("State {} not found".format(state))
        count = 0
        count2 = 0
        
        #get pct
        while count < len(data):
            if state == data[count][0]:
                pos = data[count][2] + data[count][3] + data[count][4] + data[count][5] + data[count][6] + data[count][7] + data[count][8]
                neg = data[count][9] + data[count][10] + data[count][11]+ data[count][12] + data[count][13] + data[count][14] + data[count][15]
                pct = pos/(pos+neg)*100
                print("Average daily positive percent: {:.1f}".format(pct))
            count += 1
            
    # third option
    elif request.lower() == "quar":
        
        #check for quarintine states
        while count < 52:
            pop = 100000/data[count][1]
            total = data[count][2] * pop + data[count][3] * pop + data[count][4] * pop + data[count][5] * pop + data[count][6] * pop + data[count][7] * pop + data[count][8] * pop
            casesPer100k = total/7
            pos = data[count][2] + data[count][3] + data[count][4] + data[count][5] + data[count][6] + data[count][7] + data[count][8]
            neg = data[count][9] + data[count][10] + data[count][11]+ data[count][12] + data[count][13] + data[count][14] + data[count][15]
            pct = pos/(pos+neg)*100
            if casesPer100k > 10 or pct > 10:
                if lis != lis + str(data[count][0]):
                    count2 += 1
                lis = lis + str(data[count][0])
                if count2 == 10:
                    lis = lis + "\n"
                    count2 = 0
                else:
                    lis = lis + " "
            count += 1
            
            #print quarinitine
        print("Quarantine states:")
        print(lis)
    
    #final option
    elif request.lower() == "high":
        top = 0
        top2 = ""
        
        #check top vs previous top
        while count < 52:
            pop = 100000/data[count][1]
            total = data[count][2] * pop + data[count][3] * pop + data[count][4] * pop + data[count][5] * pop + data[count][6] * pop + data[count][7] * pop + data[count][8] * pop
            casesPer100k = total/7
            if casesPer100k > top:
                top = casesPer100k
                top2 = data[count][0]
            count += 1
        
        #print top
        print("State with highest infection rate is {}".format(top2))
        print("Rate is {:.1f} per 100,000 people".format(top))
        
    #reply if input is invalid
    elif request.lower() != "sike lol":
        print("Unrecognized request")