# -*- coding: utf-8 -*-
"""
Created on Wed Oct 19 23:02:14 2022

@author: roec3
"""

#imports
import hw5_util

#user inputs and prints
n = int(input("Enter a grid index less than or equal to 3 (0 to end): "))
print(n)
yon = input("Should the grid be printed (Y or N): ")
print(yon)
yon = yon.lower()

#variables
start = hw5_util.get_start_locations(n)
length = len(start)
counter = 0
totalR = len(hw5_util.get_grid(n))
totalC = len(hw5_util.get_grid(n)[0])
counter3 = 0

#check if yes
if yon == "y":
    grid = ""
    #grid number
    print("Grid {}".format(n))
    
    #make grid
    while counter3 < totalR:
        counter4 = 0
        if counter3 > 0:
            grid = grid + "\n"
        while counter4 < totalC:
            grid = grid + " "*(4-len(str(hw5_util.get_grid(n)[counter3][counter4])))+"{}".format(hw5_util.get_grid(n)[counter3][counter4])
            counter4 += 1
        counter3 += 1
    print(grid.replace("[","  ").replace("]","").replace(","," "))
    
#row and column amount
print("Grid has {} rows and {} columns".format(totalR,totalC))

#reset and new variables
counter3 = 0
modR = totalR - 1
modC = totalC - 1

#neighbors
while counter < length:
    lis = []
    if start[counter][0] != 0 and start[counter][0] != modR:
        lis.append(" ({}, {})".format(start[counter][0]+1,start[counter][1]))
        lis.append(" ({}, {})".format(start[counter][0]-1,start[counter][1]))
    elif start[counter][0] == modR:
        lis.append(" ({}, {})".format(start[counter][0]-1,start[counter][1]))
    elif start[counter][0] == 0:
        lis.append(" ({}, {})".format(start[counter][0]+1,start[counter][1]))
    if start[counter][1] != 0 and start[counter][1] != modC:
        lis.append(" ({}, {})".format(start[counter][0],start[counter][1]+1))
        lis.append(" ({}, {})".format(start[counter][0],start[counter][1]-1))
    elif start[counter][1] == modC:
        lis.append(" ({}, {})".format(start[counter][0],start[counter][1]-1))
    elif start[counter][1] == 0:
        lis.append(" ({}, {})".format(start[counter][0],start[counter][1]+1))
    lisLen = len(lis)
    counter2 = 0
    string = ""
    lis.sort()
    
    #create neighbors string
    while counter2 < lisLen:
        string = string + str(lis[counter2])
        counter2 += 1
    print("Neighbors of ({}, {}):{}".format(start[counter][0],start[counter][1],string))
    counter += 1

#path variables
path = hw5_util.get_path(n)
grid2 = hw5_util.get_grid(n)
pathlen = len(path)
counter5 = 0
u = 0
d = 0
check = 0

#path finder and count maker
while counter5 < pathlen - 1:
    amount = grid2[path[counter5+1][0]][path[counter5+1][1]] - grid2[path[counter5][0]][path[counter5][1]] 
    if amount > 0:
        u = u + amount
    elif amount < 0:
        d = d + abs(amount)
    if abs(path[counter5+1][0] - path[counter5][0]) + abs(path[counter5+1][1] - path[counter5][1]) > 1:
        check = 1
        print("Path: invalid step from ({}, {}) to ({}, {})".format(path[counter5][0],path[counter5][1],path[counter5+1][0],path[counter5+1][1]))
    counter5 += 1
if check == 0:
    print("Valid path")
    print("Downward {}".format(d))
    print("Upward {}".format(u))