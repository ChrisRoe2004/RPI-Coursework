# -*- coding: utf-8 -*-
"""
Created on Wed Nov  9 23:20:16 2022

@author: roec3
"""

#user inputs
dictWords = input("Dictionary file => ").strip()
print(dictWords)
inputWords = input("Input file => ").strip()
print(inputWords)
subWords = input("Keyboard file => ").strip()
print(subWords)

#dictionaries
dictionary = dict()
validWords = dict()
subLettersDict = dict()

#lists
subLetters = []
letters = ["a","b","c","d","e","f","g","h","i","j","k","l","m","n","o","p","q","r","s","t","u","v","w","x","y","z"]
dict2 = []

#counters
words = 0

#read and split dictionary file
dictFile = open(dictWords,"r")
dictFile = dictFile.readlines()

#loops through words in dictFile
for x in range(len(dictFile)):
    tempDict = dictFile[x].split(",")
    dictionary[tempDict[0]] = float(tempDict[1].strip())
    dict2.append(tempDict[0])
#creat a list of letter replacements
subFile = open(subWords,"r")
subFile = subFile.readlines()
for x in range(len(subFile)):
    tempSub = subFile[x].strip().split()
    subLettersDict[tempSub[0]] = tempSub[1:]

#loops through subFiles
for x in range(len(subFile)):
    subLetters.append(subFile[x].strip().split(" "))

#read and create a list from input words
inputFile = open(inputWords,"r")
inputFile = inputFile.readlines()

#loops through all words
for x in range(len(inputFile)):
    
    #checks if word is valid
    if inputFile[x].strip() in dict2:
        validWords[inputFile[x].strip()] = "!"
    else:
        validWords[inputFile[x].strip()] = set()
        #checks if word has an extra letter
        for y in range(len(inputFile[x].strip())):
            tempWord = inputFile.copy()
            tempWord2 = list(tempWord[x].strip())
            tempWord2[y] = ""
            tempWord2 = "".join(tempWord2)
            if tempWord2 in dict2:
                if tempWord2 in validWords:
                    break
                validWords[inputFile[x].strip()].add(tempWord2)
        
        #checks if a word is missing a letter
        for y in range(len(inputFile[x].strip())+1):
            for z in range(len(letters)):
                tempWord = inputFile.copy()
                tempWord2 = list(tempWord[x].strip())
                tempWord2.insert(y,letters[z])
                tempWord2 = "".join(tempWord2)
                if tempWord2 in dict2:
                    if tempWord2 in validWords:
                        break
                    validWords[inputFile[x].strip()].add(tempWord2)
                    
        #checks if a word needs swapped
        for y in range(len(inputFile[x].strip())):
            if y+2 <= len(inputFile[x].strip()):
                tempWord = inputFile.copy()
                tempWord2 = tempWord[x].strip()
                letter1 = tempWord2[y]
                tempWord2 = list(tempWord2)
                tempWord2[y] = tempWord2[y+1]
                tempWord2[y+1] = letter1
                tempWord2 = "".join(tempWord2)
                if tempWord2 in dict2:
                    if tempWord2 in validWords:
                        break
                    validWords[inputFile[x].strip()].add(tempWord2)
                
        #swaps character with a close character
        for y in range(len(inputFile[x].strip())):
            tempWord = inputFile.copy()
            tempWord2 = tempWord[x].strip()
            tempWord2 = list(tempWord2)
            for i in subLettersDict[inputFile[x].strip()[y]]:
                tempWord2 = list(tempWord2)
                tempWord2[y] = i
                tempWord2 = "".join(tempWord2)
                if tempWord2 in dict2:
                    if tempWord2 in validWords:
                        break
                    validWords[inputFile[x].strip()].add(tempWord2)
   
#sorter
for x in validWords:
    sortedV = []
    if validWords[x] != "!":
        for y in validWords[x]:
            frequency = dictionary[y]
            sortedV.append((frequency,y))
        sortedV.sort(reverse=True)
        sortedV2  = []
        for y in range(len(sortedV)):
            sortedV2.append(sortedV[y][1])
        validWords[x] = sortedV2
        
      
#create lists of the words and outputs
words = list(validWords.keys())
output = list(validWords.values())

#print statements
for x in range(len(validWords)):
    found = "FOUND"
    number = str(len(output[x]))+":"
    if len(output[x]) < 1:
        found = "NOT FOUND"
        number = ""
    if output[x] == "!":
        number = ""
    space = " "
    if len(number) > 2:
        space = ""
    print("{} -> {} {}{}  {}".format(words[x].rjust(15),found,space,number,list(output[x])[:3]).replace("[","").replace("]","").replace("'","").replace(",","").replace("set()","").replace("!","").replace("      [! ! S]","").rstrip())