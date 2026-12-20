# -*- coding: utf-8 -*-
"""
Description: A program to make a box and put the dimentions of the box in the box

@author: roec3
"""

#imports
import math as m

#user inputs and immediate prints
char = str(input("Enter frame character ==> ")).strip()
print(char)
height = int(input("Height of box ==> ").strip())
print(height)
width = int(input("Width of box ==> ").strip())
print(width)

#simplification variables
dimentions = str(width) + "x" + str(height)
row = (width-3-len(str(height))-len(str(width)))//2
uneven_check = ((row)+(width-5)%2+(m.ceil((len(str(width))+len(str(height))+1)/3)-1))

#print statements and math
print("\nBox:")
print(char*width+("\n"+char+" "*(width-2)+char)*((height//2)+height%2-2))
print(char+" "*(row)+dimentions+" "*uneven_check+char)
print((char+" "*(width-2)+char+"\n")*((height//2)+2*height%2-1)+char*width)