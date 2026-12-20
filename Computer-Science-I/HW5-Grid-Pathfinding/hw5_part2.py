# -*- coding: utf-8 -*-
"""
Created on Thu Oct 20 01:05:00 2022

@author: roec3
"""

#imports
import hw5_util as util

#neighbor function
def neighbor(start):
    totalR = len(util.get_grid(gridIndex))
    totalC = len(util.get_grid(gridIndex)[0])
    modR = totalR - 1
    modC = totalC - 1
    counter = 0
    length = len(util.get_start_locations(gridIndex))
    while counter < length:
        lis = []
        if start[0] != 0 and start[0] != modR:
            lis.append((start[0]+1,start[1]))
            lis.append((start[0]-1,start[1]))
        elif start[0] == modR:
            lis.append((start[0]-1,start[1]))
        elif start[0] == 0:
            lis.append((start[0]+1,start[1]))
        if start[1] != 0 and start[1] != modC:
            lis.append((start[0],start[1]+1))
            lis.append((start[0],start[1]-1))
        elif start[1] == modC:
            lis.append((start[0],start[1]-1))
        elif start[1] == 0:
            lis.append((start[0],start[1]+1))
        counter += 1
    return lis

#path function
def path(pt, numGlobal, maxH, isSteep):
    isDone = False
    pathList = [pt]
    pathString = ""
    while isDone == False:
        val = grid[pt[0]][pt[1]]
        bestMove = -1
        isDone = True
        addToPath = 0
        for x in neighbor(pt):
            if isSteep == True:
                if grid[x[0]][x[1]] - val > 0 and grid[x[0]][x[1]] - val <= maxH:
                    if grid[x[0]][x[1]] - val > bestMove:
                        bestMove = grid[x[0]][x[1]] - val
                        isDone = False
                        addToPath = x
            else:
                if grid[x[0]][x[1]] - val > 0 and grid[x[0]][x[1]] - val <= maxH:
                    if grid[x[0]][x[1]] - val < bestMove or bestMove == -1:
                        bestMove = grid[x[0]][x[1]] - val
                        isDone = False
                        addToPath = x
        if addToPath != 0:
            pt = addToPath
            pathList.append(addToPath)
    if pathList[-1] == (globalMax[1], globalMax[2]):
        if isSteep == True:
            print("steepest path")
        elif isSteep == False:
            print("most gradual path")
        for x in range(len(pathList)):
            print(pathList[x],"", end="")
            
            if (x + 1 ) % 5 == 0:
                print("")
        if len(pathList) != 5:    
            print("")
        print("global maximum")
    elif bestMove == grid[0][1]:
        if isSteep == True:
            print("steepest path")
        elif isSteep == False:
            print("most gradual path")
        for x in range(len(pathList)):
            print(pathList[x],"", end="")
            
            if (x + 1 ) % 5 == 0:
                print("")
        if len(pathList) != 5:
            print("")
        print("local maximum")
    else:
        if isSteep == True:
            print("steepest path")
        elif isSteep == False:
            print("most gradual path")
        for x in range(len(pathList)):
            print(pathList[x],"", end="")
            
            if (x + 1 ) % 5 == 0:
                print("")
        if len(pathList) != 5:
            print("")
        print("no maximum")
            

#user inputs and immediate prints
gridIndex = int(input("Enter a grid index less than or equal to 3 (0 to end): "))
print(gridIndex)
maxH = int(input("Enter the maximum step height: "))
print(maxH)
yon = input("Should the path grid be printed (Y or N): ")
print(yon)
yon = yon.lower()

#variables
numbers = []
grid = util.get_grid(gridIndex)
globalMax = [0,0,0]
start = util.get_start_locations(gridIndex)

#row and column count
rows = len(util.get_grid(gridIndex))
columns = len(util.get_grid(gridIndex)[0])
print("Grid has {} rows and {} columns".format(rows, columns))

#global max finder
for x in range(rows):
    for y in range(columns):
        if grid[x][y] > globalMax[0]:
            globalMax[0] = grid[x][y]
            globalMax[1] = x
            globalMax[2] = y
print("global max: ({}, {}) {}".format(globalMax[1],globalMax[2],globalMax[0]))

#global, local, or no maxima print outputs
counter = 0
for x in range(len(start)):
    if counter%2 == 0:
        print("===")
    else:
        print("...")
    counter += 1
    path(start[x], globalMax[0],maxH, True)
    if counter%2 == 0:
        print("===")
    else:
        print("...")
    counter += 1
    path(start[x], globalMax[0],maxH, False)
if counter%2 == 0:
    print("===")
else:
    print("...")