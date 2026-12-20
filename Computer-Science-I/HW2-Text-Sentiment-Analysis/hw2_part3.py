# -*- coding: utf-8 -*-
"""
Created on Thu Sep 22 18:54:20 2022

@author: roec3
"""

#user input and immediate print
sentence = input("Enter a sentence => ")
print(sentence)

#transfers the sentence to lowercase
sentence = sentence.lower()

#lists of positive and negative words
happy = ("laugh", "happiness", "love", "excellent", "good", "smile")
sad = ("bad","sad","terrible", "horrible", "problem", "hate")

#functions
def number_happy(Sentence):
    happyNum = Sentence.count(happy[0]) + Sentence.count(happy[1]) + Sentence.count(happy[2]) + Sentence.count(happy[3]) + Sentence.count(happy[4]) + Sentence.count(happy[5])
    return happyNum
def number_sad(Sentence):
    sadNum = Sentence.count(sad[0]) + Sentence.count(sad[1]) + Sentence.count(sad[2]) + Sentence.count(sad[3]) + Sentence.count(sad[4]) + Sentence.count(sad[5])
    return sadNum

#sentiment maker
pos =  "+"*int(number_happy(sentence))
neg =  "-"*int(number_sad(sentence))
print("Sentiment: {0}{1}".format(pos,neg))

#'This is a ____ sentence." if, elif, else statements
if len(pos) > len(neg):
    print("This is a happy sentence.")
elif len(neg) > len(pos):
    print("This is a sad sentence.")
else:
    print("This is a neutral sentence.")