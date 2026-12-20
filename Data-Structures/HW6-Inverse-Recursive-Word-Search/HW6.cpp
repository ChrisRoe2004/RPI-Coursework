//includes
#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

//makes sure that it can be places 
bool validatePlace(int width, int height, int x, int y, std::string &word, 
int dx, int dy, std::vector<std::vector<char>> &grid, 
std::vector<std::string> &posWords) {
    
    //word length
    int length = word.size();

    //final coordinates
    int r = y + (length - 1) * dy;
    int c = x + (length - 1) * dx;

    //check if it is in bounds
    if ( r < 0 || r >= height || c < 0 || c >= width) {
        return false;
    }

    //checks if a space was used


    //loop through word
    for (unsigned int z = 0; z < length; z++) {

        //set current x and y
        int currentY = y + z * dy;
        int currentX = x + z * dx;

        //if it can't be places return false
        if (grid[currentY][currentX] != ' ' && grid[currentY][currentX] != word[z]) {
            return false;
        }

        
    }


    //if no problems, return true
    return true;
}

//get rid of searches that have forbidden words
bool destroySearches(std::vector<std::vector<char>> &grid, int width,
int height, int x, int y, std::vector<std::string> &negWords, bool space);

//replace the blanks
bool fillBlanks(std::vector<std::vector<char>> &grid, int index,
int width, int height, std::vector<std::string> &negWords,
std::vector<std::vector<std::vector<char>>> &allSolutions, bool one) {
    while (index < width * height && grid[index / width][index % width] != ' ')
        index++;
    if (index == width * height) {
        allSolutions.push_back(grid);
        return one;
    }
    int y = index / width, x = index % width;
    for (char c = 'a'; c <= 'z'; c++) {
        grid[y][x] = c;
        if (destroySearches(grid, width, height, 0, 0, negWords, false) &&
            fillBlanks(grid, index + 1, width, height, negWords, allSolutions, one)) {
            grid[y][x] = ' ';
            return true;
        }
    }
    grid[y][x] = ' ';
    return false;
}

//create the word searches
bool makeSearches(std::vector<std::vector<std::vector<char>>> &allSolutions,
std::vector<std::string> &posWords, std::vector<std::string> &negWords,
int height, int width, std::vector<std::vector<char>> &grid, int index, bool one) {
    if (index == posWords.size()) {
        return fillBlanks(grid, 0, width, height, negWords, allSolutions, one);
    }
    std::string word = posWords[index];
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    if (dy == 0 && dx == 0) continue;
                    if (!validatePlace(width, height, x, y, word, dx, dy, grid, posWords)) continue;
                    std::vector<std::vector<char>> nextGrid = grid;
                    for (int z = 0; z < (int)word.size(); z++)
                        nextGrid[y + z * dy][x + z * dx] = word[z];
                    if (destroySearches(nextGrid, width, height, 0, 0, negWords, false) &&
                        makeSearches(allSolutions, posWords, negWords, height, width, nextGrid, index + 1, one))
                        return true;
                }
            }
        }
    }
    return false;
}

//get rid of searches that have forbidden words
bool destroySearches(std::vector<std::vector<char>> &grid, int width, 
int height, int x, int y, std::vector<std::string> &negWords, bool space) {
    
    //check if it is out of bounds
    if (x == width) {
        x = 0;
        y++;
    }
    if (y == height) {
        return true;
    }

    if (space == true && grid[y][x] == ' ') {
        return false;
    }


    //set tempWord
    std::string tempWord = "";

    //horizontal positive
    for (int a = 0; x + a < width; a++) {
        tempWord += grid[y][x+a];
        for (unsigned int b = 0; b < negWords.size(); b++) {
            if (tempWord == negWords[b]) {
                return false;
            }
        }
    }

    //set tempWord
    tempWord = "";

    //horizontal negative
    
    for (int a = 0; x - a >= 0; a++) {
        tempWord += grid[y][x-a];
        for (unsigned int b = 0; b < negWords.size(); b++) {
            if (tempWord == negWords[b]) {
                return false;
            }
        }
    }

    //set tempWord
    tempWord = "";

    //vertical positive
    for (int a = 0; y + a < height; a++) {
        tempWord += grid[y+a][x];  
        for (unsigned int b = 0; b < negWords.size(); b++) {
            if (tempWord == negWords[b]) {
                return false;
            }
        }
    }

    //set tempWord
    tempWord = "";

    //vertical negative
    for (int a = 0; y - a >= 0; a++) {
        tempWord += grid[y-a][x];
        for (unsigned int b = 0; b < negWords.size(); b++) {
            if (tempWord == negWords[b]) {
                return false;
            }
        }
    }

    //set tempWord
    tempWord = "";

    //diagonal 1 positive 
    for (int a = 0; y + a < height && x+a < width; a++) {
        tempWord += grid[y+a][x+a];
        for (unsigned int b = 0; b < negWords.size(); b++) {
            if (tempWord == negWords[b]) {
                return false;
            }
        }
    }

    //set tempWord
    tempWord = "";

    //diagonal 1 negative
    for (int a = 0; y - a >= 0 && x - a >= 0; a++) {
        tempWord += grid[y-a][x-a];
        for (unsigned int b = 0; b < negWords.size(); b++) {
            if (tempWord == negWords[b]) {
                return false;
            }
        }
    }

    //set tempWord
    tempWord = "";

    //diagonal 2 negative
    for (int a = 0; y + a < height && x - a >= 0; a++) {
        tempWord += grid[y+a][x-a];
        for (unsigned int b = 0; b < negWords.size(); b++) {
            if (tempWord == negWords[b]) {
                return false;
            }
        }
    }

    //set tempWord
    tempWord = "";

    //diagonal 2 positive
    for (int a = 0; y - a >= 0 && x + a < width; a++) {
        tempWord += grid[y-a][x+a];
        for (unsigned int b = 0; b < negWords.size(); b++) {
            if (tempWord == negWords[b]) {
                return false;
            }
        }
    }

    //recusrion
    return destroySearches(grid, width, height, x+1, y, negWords, space);

}

//main function
int main(int argc, char* argv[]) {

    //errors
    if (argc > 4) {
        std::cerr << "ERROR: TOO MANY ARGUMENTS" << std::endl;
        return 1;
    }
    if (argc < 4) {
        std::cerr << "ERROR: TOO FEW ARGUMENTS" << std::endl;
        return 1;
    }

    //get input and output files and other stuff from command line
    std::ifstream input (argv[1]); 
    std::ofstream output (argv[2]); 
    std::string type = argv[3];

    //make variables
    std::vector<std::string> yesWords;
    std::vector<std::string> noWords;
    std::vector<std::string> yesWordsReverse;
    std::vector<std::string> noWordsReverse;
    std::vector<std::string> totalWords;
    std::vector<std::vector<std::vector<char>>> allSolutions;
    std::string word;
    int width = 0;
    int height = 0;

    //check if it is an actual file
    if (input.is_open() == false) {
        std::cerr << "Not a readable file" << std::endl;
        return 1;
    }

    //grab the words
    while (input >> word) {
        totalWords.push_back(word);
    }

    //set words and dimentions
    for (unsigned int x = 0; x < totalWords.size(); x++) {
        
        //get width
        if (x == 0) {
            width = stoi(totalWords[x]);
        }

        //get height
        else if (x == 1) {
            height = stoi(totalWords[x]);
        }
        else {

            //get needed words
            if ((totalWords[x] == "+" || totalWords[x] == "-") && x + 1 == totalWords.size()) return 1;
            if (totalWords[x] == "+") {

                //word length
                int n = totalWords[x+1].size();

                //pushback
                yesWords.push_back(totalWords[x+1]);

                //reverses word and pushes back
                for (unsigned int y = 0; y < n/2; y++) {
                    char temp = totalWords[x+1][y];
                    totalWords[x+1][y] = totalWords[x+1][n-y-1];
                    totalWords[x+1][n-y-1] = temp;
                }
                yesWordsReverse.push_back(totalWords[x+1]);
            }

            //gets banned words
            else if (totalWords[x] == "-") {

                //word length
                int n = totalWords[x+1].size();

                //pushback
                noWords.push_back(totalWords[x+1]);

                //reverses word and pushes back
                for (unsigned int y = 0; y < n/2; y++) {
                    char temp = totalWords[x+1][y];
                    totalWords[x+1][y] = totalWords[x+1][n-y-1];
                    totalWords[x+1][n-y-1] = temp;
                }
                noWords.push_back(totalWords[x+1]);
            }
        }
    }

    if (width <= 0 || height <= 0 || !output ||
        (type != "one_solution" && type != "all_solutions")) return 1;

    //close file
    input.close();

    //more variables
    std::vector<std::vector<char>> grid(height, std::vector<char>(width, ' '));

    //place longer words first
    std::stable_sort(yesWords.begin(), yesWords.end(),
        [](const std::string &a, const std::string &b) { return a.size() > b.size(); });
    makeSearches(allSolutions, yesWords, noWords, height, width, grid, 0, type == "one_solution");

    //erase duplicates
    std::sort(allSolutions.begin(), allSolutions.end());
    allSolutions.erase(std::unique(allSolutions.begin(), 
    allSolutions.end()),allSolutions.end());

    //print
    //no solutions
    if (allSolutions.size() == 0) {
        output << "No solutions found" << std::endl;
        return 0;
    }

    //all Solutions
    if(type == "all_solutions") {

        //solution count
        output << allSolutions.size() << " solution(s)\n";
        for (unsigned int x = 0; x < allSolutions.size(); x++) {

            //start the board
            output << "Board:\n";
            for (unsigned int y = 0; y < allSolutions[x].size(); y++) {

                //spacing
                output << "  ";
                for (unsigned int z = 0; z < allSolutions[x][y].size(); z++) {

                    //print letters
                    output << allSolutions[x][y][z];
                }

                //new line
                output << "\n";
            }
        }
    }

    //one solution
    else if (type == "one_solution") {

        //start the board
        output << "Board:\n";
        for (unsigned int x = 0; x < allSolutions[0].size(); x++) {

            //spacing
            output << "  ";
            for (unsigned int y = 0; y < allSolutions[0][x].size(); y++) {

                //print letters
                output << allSolutions[0][x][y];
            }

            //new line
            output << "\n";
        }
    }
}