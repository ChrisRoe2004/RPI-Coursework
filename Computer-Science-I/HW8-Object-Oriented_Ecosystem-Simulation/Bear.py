#bear class
class Bear(object):
    
    #initialization function
    def __init__(self,row,column,direction):
        self.row = row
        self.column = column
        self.dir = direction
        self.sleep = 0
    
    #string function
    def __str__(self):
        if self.sleep == 0:
            text = "Bear at ({},{}) moving {}\n".format(str(self.row),str(self.column),self.dir)
        else:
            text = "Bear at ({},{}) moving {} - Asleep for {} more turns\n".format(self.row,self.column, self.dir, self.sleep)
        return text
    #move bear based on direction
    def move(self, berry, tour):
        berriesEaten = 0
        onTourist = False
        
        #check if its at a tourist
        for t in tour:
            if t.row == self.row and t.column == self.column:
                onTourist = True
                self.sleep = 3
                break
        
        #if false move
        while berriesEaten < 30 and self.sleep == 0:
                
                
            #check if its at a tourist
            for t in tour:
                if t.row == self.row and t.column == self.column:
                    onTourist = True
                    self.sleep = 3
                    berriesEaten = 30
                    break
                
            #if not on tourist
            if onTourist == False:
                
                #check if in bounds
                if self.row < 0 or self.column < 0 or self.row > len(berry.grid2)-1 or self.column > len(berry.grid2)-1:
                    berriesEaten = 30
                    break
                
                #berries eaten check
                if berriesEaten + berry.grid2[self.row][self.column] < 30:
                    berriesEaten += berry.grid2[self.row][self.column]
                    berry.grid2[self.row][self.column]=0
                else:
                    berry.grid2[self.row][self.column] -= 30-berriesEaten
                    berriesEaten = 30
                    
                #bear moves based on DIR
                if berriesEaten < 30:
                    if self.dir == "N":
                        self.row -= 1
             
                    elif self.dir == "E":
                        self.column += 1
              
                    elif self.dir == "S":
                        self.row += 1
             
                    elif self.dir == "W":
                        self.column -= 1
                     
                    elif self.dir == "NE":
                        self.row -= 1
                        self.column += 1
                
                    elif self.dir == "NW":
                        self.row -= 1
                        self.column -= 1
                        
                    elif self.dir == "SE":
                        self.row += 1
                        self.column += 1
                    
                    elif self.dir == "SW":
                        self.row += 1
                        self.column -= 1
        #bear is alseep  
        if self.sleep > 0:
            self.sleep -= 1
        if self.sleep == 0:
            onTourist = False
            
            
