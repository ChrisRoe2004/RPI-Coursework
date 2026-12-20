# -*- coding: utf-8 -*-
"""
Created on Fri Nov 11 15:29:15 2022

@author: roec3
"""

#imports
import json
if __name__ == "__main__":
    movies = json.loads(open("movies.json").read())
    ratings = json.loads(open("ratings.json").read())
    
#user inputs
yearMin = int(input("Min year => "))
print(yearMin)
yearMax = int(input("Max year => "))
print(yearMax)
w1 = input("Weight for IMDB => ").strip()
print(w1)
w1 = float(w1)
w2 = input("Weight for Twitter => ").strip()
print(w2,end="\n\n")
w2 = float(w2)
genre = ""

#while loop that runs until 'genre' is equal to "stop"
while genre != "Stop":
    genre = input("What genre do you want to see? ").strip()
    print(genre,end="\n")
    genre = genre.title()
    
    #breaks if 'genre' is equal to "stop"
    if genre == "Stop":
        break
    
    print("")
    
    #lists
    movieIDs = []
    moviesIG = []
    movieRate = []
    
    #gets list of movies on Twitter and IMDB
    for x in movies:
        if x in ratings:
            movieIDs.append(x)
           
    #gets list of movies in genre, has more than 2 ratings, and within years
    for x in movies:
        if x in movieIDs:
            if genre in movies[x]["genre"] and len(ratings[x]) >= 3 and movies[x]["movie_year"] >= yearMin and movies[x]["movie_year"] <= yearMax:
                moviesIG.append(x)
    
    #checks if no movies
    if len(moviesIG) == 0:
        print("No {} movie found in {} through {}".format(genre,yearMin,yearMax),end="\n\n")
    else:   
        
        #gets combined rating and names
        for x in moviesIG:
            rateTwit = sum(ratings[x])/len(ratings[x])
            rateIMDB = float(movies[x]["rating"])
            movieRate.append(((w1*rateIMDB+w2*rateTwit)/(w1+w2),movies[x]["name"],movies[x]["movie_year"]))
        
        #get the best and worst movie
        movieRate.sort()
        worstMovie = movieRate[0]
        bestMovie = movieRate[-1]
        
        #print statements
        print("Best:\n        Released in {}, {} has a rating of {:.2f}".format(bestMovie[2],bestMovie[1],bestMovie[0]),end="\n\n")
        print("Worst:\n        Released in {}, {} has a rating of {:.2f}".format(worstMovie[2],worstMovie[1],worstMovie[0]),end="\n\n")