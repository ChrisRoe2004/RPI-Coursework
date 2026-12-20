# -*- coding: utf-8 -*-
"""
Description: A program that takes user inputs and makes a Mad Lib out of them

@author: roec3
"""

#Asks for user inputs and immediately prints out their response
print("Let's play Mad Libs for Homework 1\nType one word responses to the following:\n")
pName = input("proper_name ==> ").strip()
print(pName)
adj = input("adjective ==> ").strip()
print(adj)
noun = input("noun ==> ").strip()
print(noun)
verb = input("verb ==> ").strip()
print(verb)
verb2 = input("verb ==> ").strip()
print(verb2)
noun2 = input("noun ==> ").strip()
print(noun2)
emotion = input("emotion ==> ").strip()
print(emotion)
verb3 = input("verb ==> ").strip()
print(verb3)
noun3 = input("noun ==> ").strip()
print(noun3)
season = input("season ==> ").strip()
print(season)
adj2 = input("adjective ==> ").strip()
print(adj2)
emotion2 = input("emotion ==> ").strip()
print(emotion2)
team = input("team-name ==> ").strip()
print(team)
noun4 = input("noun ==> ").strip()
print(noun4)
adj3 = input("adjective ==> ").strip()
print(adj3)

#Prints out the preperation and the Mad Lib response with the user inputs filled in via string format
print("\nHere is your Mad Lib...\n")
print("""Good morning {0}!

  This will be a/an {1} {2}! Are you {3} forward to it?
  You will {4} a lot of {5} and feel {6} when you do.
  If you do not, you will {7} this {8}.

  This {9} was {10}. Were you {11} when {12} won 
  the {13}?

  Have a/an {14} day!""".format(pName, adj, noun, verb, verb2, noun2, emotion, verb3, noun3, season, adj2, emotion2, team, noun4, adj3))