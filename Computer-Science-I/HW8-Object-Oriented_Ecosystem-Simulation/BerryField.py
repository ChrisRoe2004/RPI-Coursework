#BerryField class
class BerryField(object):
    
    #initializer
    def __init__(self, grid, bear, tour):
        self.grid = grid
        self.max = len(grid)-1
        self.bear = bear
        self.tour = tour
        self.berryTotal = 0
        self.field = ""
        self.grid2 = []
        for i in self.grid:
            self.grid2.append(i.copy())

    #string function
    def __str__(self):
        
        self.berryTotal = 0
        
        #gets total berries
        for i in range(len(self.grid2)):
            for j in range(len(self.grid2[i])):
                self.berryTotal += self.grid2[i][j]
        self.field = "Field has {} berries.\n".format(self.berryTotal)
        
        #sets grid to grid2
        for i in range(len(self.grid)):
            for j in range(len(self.grid[i])):
                self.grid[i][j] = self.grid2[i][j]
        
        #checks for bears
        for i in range(len(self.bear)):
            self.grid[self.bear[i].row][self.bear[i].column] = "B"
            
        #checks for tourists
        for i in range(len(self.tour)):
            
            #checks for if a bear is with tourist
            if self.grid[self.tour[i].row][self.tour[i].column] == "B":
                self.grid[self.tour[i].row][self.tour[i].column] = "X"
            else:
                self.grid[self.tour[i].row][self.tour[i].column] = "T"
                
        #prints number if neither are true
        for i in range(len(self.grid)):
            for j in range(len(self.grid[0])):
                self.field = self.field + "{:>4}".format(str(self.grid[i][j]))
            self.field.strip()
            self.field = self.field + "\n"
        
        #return
        return str(self.field)
    
    #new berry total function
    def total(self):
        self.berryTotal = 0
        
        #gets total berries
        for i in range(len(self.grid2)):
            for j in range(len(self.grid2[i])):
                self.berryTotal += self.grid2[i][j]
        return self.berryTotal
    
    #berry grow function
    def berryGrow(self):
        for i in range(len(self.grid2)):
            for j in range(len(self.grid2[i])):
                if str(self.grid2[i][j]).isdigit():
                    if 1 <= self.grid2[i][j] < 10:
                        self.grid2[i][j] += 1
        return self.grid2
    
    #berry spread function
    def berrySpread(self):
        for i in range(len(self.grid2)):
            for j in range(len(self.grid2[i])):
                if self.grid2[i][j] == 10:
                    
                    #all the possible configurations and locations that are in bounds
                    if i == 0 and j == 0:
                        if self.grid2[i+1][j] == 0:
                            self.grid2[i+1][j] = 1
                        if self.grid2[i+1][j+1] == 0:
                            self.grid2[i+1][j+1] = 1
                        if self.grid2[i][j+1] == 0:
                            self.grid2[i][j+1] = 1
                    elif i == len(self.grid2)-1 and j == 0:
                        if self.grid2[i-1][j] == 0:
                            self.grid2[i-1][j] = 1
                        if self.grid2[i-1][j+1] == 0:
                            self.grid2[i-1][j+1] = 1
                        if self.grid2[i][j+1] == 0:
                            self.grid2[i][j+1] = 1
                    elif i == 0 and j == len(self.grid2)-1:
                        if self.grid2[i+1][j] == 0:
                            self.grid2[i+1][j] = 1
                        if self.grid2[i+1][j-1] == 0:
                            self.grid2[i+1][j-1] = 1
                        if self.grid2[i][j-1] == 0:
                            self.grid2[i][j-1] = 1
                    elif i == len(self.grid2)-1 and j == len(self.grid2)-1:
                        if self.grid2[i-1][j] == 0:
                            self.grid2[i-1][j] = 1
                        if self.grid2[i-1][j-1] == 0:
                            self.grid2[i-1][j-1] = 1
                        if self.grid2[i][j-1] == 0:
                            self.grid2[i][j-1] = 1
                    elif i == 0:
                        if self.grid2[i+1][j-1] == 0:
                            self.grid2[i+1][j-1] = 1
                        if self.grid2[i+1][j] == 0:
                            self.grid2[i+1][j] = 1
                        if self.grid2[i+1][j+1] == 0:
                            self.grid2[i+1][j+1] = 1
                        if self.grid2[i][j-1] == 0:
                            self.grid2[i][j-1] = 1
                        if self.grid2[i][j+1] == 0:
                            self.grid2[i][j+1] = 1
                    elif i == len(self.grid2)-1:
                        if self.grid2[i-1][j-1] == 0:
                            self.grid2[i-1][j-1] = 1
                        if self.grid2[i-1][j] == 0:
                            self.grid2[i-1][j] = 1
                        if self.grid2[i-1][j+1] == 0:
                            self.grid2[i-1][j+1] = 1
                        if self.grid2[i][j-1] == 0:
                            self.grid2[i][j-1] = 1
                        if self.grid2[i][j+1] == 0:
                            self.grid2[i][j+1] = 1
                    elif j == 0:
                        if self.grid2[i-1][j+1] == 0:
                            self.grid2[i-1][j+1] = 1
                        if self.grid2[i][j+1] == 0:
                            self.grid2[i][j+1] = 1
                        if self.grid2[i+1][j+1] == 0:
                            self.grid2[i+1][j+1] = 1
                        if self.grid2[i-1][j] == 0:
                            self.grid2[i-1][j] = 1
                        if self.grid2[i+1][j] == 0:
                            self.grid2[i+1][j] = 1
                    elif j == len(self.grid2)-1:
                        if self.grid2[i-1][j-1] == 0:
                            self.grid2[i-1][j-1] = 1
                        if self.grid2[i][j-1] == 0:
                            self.grid2[i][j-1] = 1
                        if self.grid2[i+1][j-1] == 0:
                            self.grid2[i+1][j-1] = 1
                        if self.grid2[i-1][j] == 0:
                            self.grid2[i-1][j] = 1
                        if self.grid2[i+1][j] == 0:
                            self.grid2[i+1][j] = 1
                    else:
                        if self.grid2[i-1][j-1] == 0:
                            self.grid2[i-1][j-1] = 1
                        if self.grid2[i][j-1] == 0:
                            self.grid2[i][j-1] = 1
                        if self.grid2[i+1][j-1] == 0:
                            self.grid2[i+1][j-1] = 1
                        if self.grid2[i+1][j] == 0:
                            self.grid2[i+1][j] = 1
                        if self.grid2[i+1][j+1] == 0:
                            self.grid2[i+1][j+1] = 1
                        if self.grid2[i][j+1] == 0:
                            self.grid2[i][j+1] = 1
                        if self.grid2[i-1][j+1] == 0:
                            self.grid2[i-1][j+1] = 1
                        if self.grid2[i-1][j] == 0:
                            self.grid2[i-1][j] = 1
        return self.grid2
    
    #update
    def update(self, bear, tour):
        self.bear = bear
        self.tour = tour
    