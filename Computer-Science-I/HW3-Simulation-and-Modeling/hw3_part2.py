# -*- coding: utf-8 -*-
"""
Created on Wed Oct  5 23:01:54 2022

@author: roec3
"""

#functions
def move_pokemon(coords, direction, steps):
    direction = direction.strip()
    if direction.lower() == "n":
        coords = (coords[0] + -1 * steps, coords[1])
    elif direction.lower() == "e":
        coords = (coords[0], coords[1] + 1 * steps)
    elif direction.lower() == "s":
        coords = (coords[0] + 1 * steps, coords[1])
    elif direction.lower() == "w":
        coords = (coords[0], coords[1] + -1 * steps)
    if coords[0] < 0:
        coords = (0, coords[1])
    if coords[0] > 150:
        coords = (150, coords[1])
    if coords[1] < 0:
        coords = (coords[0], 0)
    if coords[1] > 150:
        coords = (coords[0], 150)
    return coords
#input variables
turns = int(input("How many turns? => "))
print(turns)
name = input("What is the name of your pikachu? => ").strip()
print(name)
often = int(input("How often do we see a Pokemon (turns)? => "))
print(often)

#variables
turn = 0
coord = (75,75)
count = []

#start
print("\nStarting simulation, turn 0 {} at (75, 75)".format(name))

#while loop
while turn < turns:
    direction = input("What direction does {} walk? => ".format(name)).strip()
    print(direction)
    coord = move_pokemon(coord, direction, 5)
    turn = turn + 1
    if turn%often == 0:
        print("Turn {}, {} at {}".format(turn, name, coord))
        typ = input("What type of pokemon do you meet (W)ater, (G)round? => ").strip()
        print(typ)
        if typ.lower() == "g":
            if direction.lower() == "n":
                coord = move_pokemon(coord, "s", 10)
            if direction.lower() == "e":
                coord = move_pokemon(coord, "w", 10)
            if direction.lower() == "s":
                coord = move_pokemon(coord, "n", 10)
            if direction.lower() == "w":
                coord = move_pokemon(coord, "e", 10)
            print("{} runs away to {}".format(name, coord))
            count.append("Lose")
        elif typ.lower() == "w":
            coord = move_pokemon(coord, direction, 1)
            print("{} wins and moves to {}".format(name, coord))
            count.append("Win")
        else:
            count.append("No Pokemon")
            
#end result
print("{} ends up at {}, Record: {}".format(name, coord, count))