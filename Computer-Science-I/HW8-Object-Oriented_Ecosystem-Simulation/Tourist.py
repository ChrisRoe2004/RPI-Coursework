

#tourist class
class Tour(object):
    
    #initializer
    def __init__(self,row,column):
        self.row = row
        self.column = column
        self.seeTurn = 0
        
    #string function
    def __str__(self):
        tours = ""
        tours = tours + "Tourist at ({},{}), {} turns without seeing a bear.\n".format(self.row,self.column,self.seeTurn)
        return tours
     
    #see function
    def see(self, bear):
        
        #initial variables
        self.bearCount = 0
        
        #loop checking for all bears
        for i in bear:
            x = abs(self.column - i.column)
            y = abs(self.row - i.row)
            dist = ((x**2)+(y**2))**0.5
            
            #see bear
            if dist <= 4:
                self.bearCount += 1
                
            #eaten
            if dist == 0:
                self.bearCount = 3
                
        #doesnt see bear
        if self.bearCount == 0:
            self.seeTurn += 1
            return self.seeTurn
        