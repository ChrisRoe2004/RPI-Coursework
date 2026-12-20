#imports
import json
from BerryField import BerryField
from Bear import Bear
from Tourist import Tour

#input file and read
file = input("Enter the json file name for the simulation => ")
print(file)
print("")
f = open(file)
data = json.loads(f.read())

#better variables
berry = data["berry_field"]
bear = []
tour = []
for i in data["active_bears"]:
    j = Bear(i[0], i[1], i[2])
    bear.append(j)

for i in data["active_tourists"]:
    j = Tour(i[0],i[1])
    tour.append(j)

#initializing print statements
print(BerryField(berry,bear,tour))
print("Active Bears:")
for i in range(len(bear)):
    print(Bear(data["active_bears"][i][0],data["active_bears"][i][1],data["active_bears"][i][2]),end="")
print("")
print("Active Tourists:")
for i in range(len(data["active_tourists"])):
    print(Tour(data["active_tourists"][i][0],data["active_tourists"][i][1]),end="")

