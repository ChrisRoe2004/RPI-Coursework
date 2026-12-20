#imports
import json
from BerryField import BerryField
from Bear import Bear
from Tourist import Tour

#input file and read
file = input("Enter the json file name for the simulation => ")
print(file)
print("")
print("Starting Configuration")
f = open(file)
data = json.loads(f.read())

#storing data as simplier variables
berry = data["berry_field"]
bear = []
bearR = []
tour = []
tourR = []
for i in data["active_bears"]:
    j = Bear(i[0], i[1], i[2])
    bear.append(j)

for i in data["active_tourists"]:
    j = Tour(i[0],i[1])
    tour.append(j)
    
for i in data["reserve_bears"]:
    j = Bear(i[0], i[1], i[2])
    bearR.append(j)
    
for i in data["reserve_tourists"]:
    j = Tour(i[0],i[1])
    tourR.append(j)

#initializing print statements
field = BerryField(berry,bear,tour)
print(field)
print("Active Bears:")
for i in range(len(bear)):
    bear1 = Bear(bear[i].row,bear[i].column,bear[i].dir)
    print(bear1,end="")
print("")
print("Active Tourists:")
for i in range(len(tour)):
    tour1 = Tour(tour[i].row,tour[i].column)
    print(tour1,end="")


#do the loop 5 times
for i in range(5):
    #start of turn
    print("\nTurn: {}".format(i+1))
    
    #grow berries and spread
    berry = field.berryGrow()
    berry = field.berrySpread()
    num = 0
    
    #get bear move and delete bears that leave
    for j in bear:
        j.move(field, tour)
    j = 0
    while j < len(bear):
        if bear[j].row < 0 or bear[j].row > len(berry)-1 or bear[j].column < 0 or bear[j].column > len(berry)-1:
            print("Bear at ({},{}) moving {} - Left the Field".format(bear[j].row,bear[j].column,bear[j].dir))
            bear.remove(bear[j])
            j -= 1
        j += 1
    field.update(bear,tour)
    
    #see bears
    for j in tour:
        j.see(bear)
       
    #check to see if tourist will leave
    j = 0
    while j < len(tour):
        if tour[j].bearCount >= 3 or tour[j].seeTurn == 3:
            print("Tourist at ({},{}), {} turns without seeing a bear. - Left the Field".format(tour[j].row,tour[j].column,tour[j].seeTurn))
            tour.remove(tour[j])
            j -= 1
        j += 1
        

        
    
    field.update(bear,tour)
    
    #print the field
    print(field)
    
    #print active bears
    print("Active Bears:")
    for j in bear:
        print(j,end="")
        
    #print active tourists
    print("\nActive Tourists:")
    for j in tour:
        print(j,end="")
    print("")
    