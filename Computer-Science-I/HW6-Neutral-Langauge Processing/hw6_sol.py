# -*- coding: utf-8 -*-
"""
Created on Thu Nov  3 18:00:33 2022

@author: roec3
"""

#imports
import re

#parse function
def parse(file):
    s = open(file,"r")
    lines = s.read().strip().lower()
    lines = re.sub(r"\s"," ", lines)
    lines = re.sub(r"[^a-z\s]","",lines).split()
    return(lines)

#average word length function
def avgLen(wordList):
    totalCount = 0
    for x in range(len(wordList)):
        totalCount += len(wordList[x])
    avg = totalCount / len(wordList) if wordList else 0
    return avg

#Word sets function
def wordSets(wordSet, length, file):
    print("3. Word sets for document {}:".format(file))
    for x in range(length):
        wordList = []
        tempVar = sorted(list(set(wordSet)))
        for y in range(len(tempVar)):
            if len(tempVar[y]) == x+1:
                wordList.append(tempVar[y])
        if len(wordList) == 0:
            print(" "*(4-len(str(x+1)))+"{}:".format(x+1)+" "*(4-len(str(len(wordList))))+"{}:".format(len(wordList)))
        elif len(wordList) <= 6:
            print(" "*(4-len(str(x+1)))+"{}:".format(x+1)+" "*(4-len(str(len(wordList))))+"{}:{}".format(len(wordList) ," "+" ".join(sorted(wordList))))
        else:
            wordList2 = [sorted(wordList)[0],sorted(wordList)[1],sorted(wordList)[2],sorted(wordList)[-3],sorted(wordList)[-2],sorted(wordList)[-1]]
            print(" "*(4-len(str(x+1)))+"{}:".format(x+1)+" "*(4-len(str(len(wordList))))+"{}: {} {} {} ... {} {} {}".format(len(wordList),wordList2[0],wordList2[1],wordList2[2],wordList2[3],wordList2[4],wordList2[5]))

#final word set function
def wordSets2(set1, set2, length):
    print("3. Word use similarity by length:")
    num = 0
    for x in range(length):
        wordList = []
        wordList2 = []
        tempVar1 = sorted(list(set(set1)))
        tempVar2 = sorted(list(set(set2)))
        for y in range(len(tempVar1)):
            if len(tempVar1[y]) == x+1:
                wordList.append(tempVar1[y])
        for y in range(len(tempVar2)):
            if len(tempVar2[y]) == x+1:
                wordList2.append(tempVar2[y])
        if len(set(wordList)) == 0 or len(set(wordList2)) == 0:
            print(" "*(4-len(str(x+1)))+"{}: ".format(x+1)+"{:.4f}".format(0))
        else:
            print(" "*(4-len(str(x+1)))+"{}: ".format(x+1)+"{:.4f}".format(len(set(wordList).intersection(set(wordList2)))/len(set(wordList).union(set(wordList2)))))

#word pair function
def wordPair(wordList, sep, file, speak):
    pairList = []
    for x in range(len(wordList)):
        for y in range(1,sep+1):
            if x+y < len(wordList):
                tempList = sorted([wordList[x],wordList[x+y]])
                pairList.append(tuple(tempList))
    totalPairs = len(pairList)
    pairList = sorted(set(pairList))
    if speak == True:
        print("4. Word pairs for document {}".format(file))
        print("  {} distinct pairs".format(len(set(pairList))))
        if len(pairList) > 10:
            for x in range(0,5):
                print("  "+pairList[x][0],pairList[x][1])       
            print("  ...")
            for x in range(-5,0):
                print("  "+pairList[x][0],pairList[x][1])
        else:
            for x in range(len(pairList)):
                print("  "+pairList[x][0],pairList[x][1])
        print("5. Ratio of distinct word pairs to total: {:.3f}".format(len(pairList)/totalPairs if totalPairs else 0))
    return pairList
    
#user inputs, files, and prints
file1 = "stop.txt"
file2 = input("Enter the first file to analyze and compare ==> ")
print(file2)
file3 = input("Enter the second file to analyze and compare ==> ")
print(file3)
sep = int(input("Enter the maximum separation between words in a pair ==> "))
print(sep)

#new names    
parseStop = parse(file1)
parse1 = parse(file2)
parse2 = parse(file3)

#remove stop words
stopWords = set(parseStop)
parse1 = [word for word in parse1 if word not in stopWords]
parse2 = [word for word in parse2 if word not in stopWords]

#word sets
maxNumList1 = []
maxNumList2 = []
for x in range(len(parse1)):
    maxNumList1.append(len(parse1[x]))
for x in range(len(parse2)):
    maxNumList2.append(len(parse2[x]))
maxNum1 = max(maxNumList1, default=0)
maxNum2 = max(maxNumList2, default=0)

#getting pair lists
pair1 = wordPair(parse1, sep, file2, False)
pair2 = wordPair(parse2, sep, file3, False)

#print statements for first file
print("\nEvaluating document {}".format(file2))
print("1. Average word length: {:.2f}".format(avgLen(parse1)))
print("2. Ratio of distinct words to total words: {:.3f}".format(len(set(parse1))/len(parse1) if parse1 else 0))
wordSets(parse1, maxNum1, file2)
wordPair(parse1, sep, file2, True)

#print statements for second file
print("\nEvaluating document {}".format(file3))
print("1. Average word length: {:.2f}".format(avgLen(parse2)))
print("2. Ratio of distinct words to total words: {:.3f}".format(len(set(parse2))/len(parse2) if parse2 else 0))
wordSets(parse2, maxNum2, file3)
wordPair(parse2, sep, file3, True)

#comparison print statements
print("\nSummary comparison")
if avgLen(parse2) > avgLen(parse1):
    print("1. {} on average uses longer words than {}".format(file3,file2))
else:
    print("1. {} on average uses longer words than {}".format(file2,file3))
print("2. Overall word use similarity: {:.3f}".format(len(set(parse1).intersection(set(parse2)))/max(1,len(set(parse1).union(set(parse2))))))
wordSets2(parse1,parse2,max(maxNum1,maxNum2))
print("4. Word pair similarity: {:.4f}".format(len(set(pair1).intersection(set(pair2)))/max(1,len(set(pair1).union(set(pair2))))))