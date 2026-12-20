//includes
#include <iostream>
#include <string>
#include <vector>
#include <cstring>
#include <fstream>
#include <sstream>

//namespace
using namespace std;

//functions for print types
//flush left
string left (string str, int length, string tempText) {

    //start of line and string
    tempText += "| " + str;

    //loop to add necessary spaces
    for (int spaces = 0; str.size() + spaces < length; spaces++) {
        tempText += " ";
    }

    //end of line
    tempText += " |\n";

    //return
    return tempText;
}

//flush right
string right (string str, int length, string tempText) {

    //remove trailing spaces
    for (int x = str.size()-1; str[x] == ' '; x--) {
        str = str.substr(0,str.size()-1);
    }

    //start of line
    tempText += "| ";

    //gets spaces on the right
    int tempSpaces = 0;
    for (int x = 0; x < str.size(); x++) {
        if (str[x] == ' ') {
            tempSpaces++;
        }
    }

    //loop to add necesary spaces
    for (int spaces = 0; str.size() + spaces < length; spaces++) {
        tempText += " ";
        
    }

    //string and end of line
    tempText += str + " |\n";

    

    //return
    return tempText;
}

//justify
string justify (string str, int length, string tempText, vector<string> phrases) {
    
    //start of line
    tempText += "| ";


    //gets spaces and stores count
    int spaces = length - str.size();
    int spaceCount = spaces;
    int strSpaces = 0;

    //counts the spaces in the string
    for (int x = 0; x < str.size(); x++) {
        if (str[x] == ' '){
            strSpaces += 1;
        }
    }

    //gets how many spaces minimum and additional
    int minSpace = 0;
    int addSpace = 0;
    if (strSpaces > 0 && str != phrases[phrases.size()-1]) {
        minSpace = spaceCount/strSpaces;
        addSpace = spaceCount%strSpaces;
    }

    //loops through the entire string
    for (int x = 0; x < length - spaceCount; x++) {
        
        //if character is a space
        if (str[x] == ' ') {

            //if character gets an additional space
            if (addSpace > 0) {
                for (int y = 0; y < minSpace + 1; y++) {
                    tempText += " ";
                }
                addSpace--;
            }

            //if not
            else {
                for (int y = 0; y < minSpace; y++) {
                    tempText += " ";
                }
            }
        }
        //adds character
        tempText += str[x];
    }

    //checks to see if spaces are needed and adds accordingly
    if (strSpaces == 0 && str.size() < length) { 
        for (int x = 0; x < length-str.size(); x++) {
            tempText += " ";
        }
    }

    //corrects the last line
    if (str.size() < length && str == phrases[phrases.size()-1]) { 
        for (int x = 0; x < length-str.size(); x++) {
            tempText += " ";
        }
    }


    //finish and return
    tempText += " |\n";
    return tempText;
}

//trapezoid
string trapezoid (string str, int length, string tempText, int extraLength) {
    //start of line and string
    tempText += "| " + str;

    //loop to add necessary spaces
    for (int spaces = 0; str.size() + spaces < length + extraLength - 1; spaces++) {
        tempText += " ";
    }
    //end of line
    tempText += "\\\n";

    //return
    return tempText;
}

//triangle
string triangle (string str, int length, string tempText, int extraLength = 0) {
    tempText += "| " + str;

    //loop to add necessary spaces
    for (int spaces = 0; str.size() + spaces < length + extraLength - 1; spaces++) {
        tempText += " ";
    }
    //end of line
    tempText += "\\\n";

    //return
    return tempText;
}

int main(int argc, char* argv[]) {
    //check if input has too many or too few arguments
    if (argc > 5) {
        cerr << "Too many arguments";
    }
    else if (argc < 5) {
        cerr << "Too few arguments";
    }

    //gets input and output files, numbers, and type
    ifstream input (argv[1]);
    ofstream output (argv[2]);
    int length = stoi(argv[3]);
    string type = argv[4];

    //other variables
    string line = "Here is an example of text justification.";
    string tempLine;
    string finalText;
    vector<string> words;
    string words2;
    vector<string> phrases;
    string phraseWords;
    string partWord;
    string oldWord;
    int extraLength = 0;

    //checks if file didnt open
    if (input.is_open() == false) {
        cerr << "Not a readable file";
    }

    //gets the words from the input file
    while (input >> words2) {
        while (words2.size() > length && type != "trapezoid" && type != "triangle") {
            partWord = words2.substr(0,length-1) + "-";
            words2 = words2.substr(length-1, words2.size());
            words.push_back(partWord);
        }
        words.push_back(words2);
    }

    //adjust length if triangle to account for tip
    if (type == "triangle") {
        length = words[0].size();
    }

    //close file
    input.close();

    //split words into groups
    int x = 0;
    while (x < words.size()) {

        //initial
        phraseWords = "";

        //loop
        for (int phraseL = 0; phraseL < length + extraLength; x++) {
        
            //checks if additional word will be too many letters
            if (phraseL + words[x].size() > length + extraLength) {
                break;
            }
            
            //increases length and adds word and space to word vector
            phraseL += words[x].size() + 1;
            phraseWords += words[x];
            phraseWords += " ";

        }

        //removes final space
        phraseWords = phraseWords.substr(0,phraseWords.size()-1);
        
        //adds more length if its a riangle or trapezoid
        if (type == "triangle" || type == "trapezoid") {
            extraLength++;
        }

        //adds words to vector
        phrases.push_back(phraseWords);
    }

        //returns extraLength to an aesthetic amount
        extraLength = 2;

    //printing
    //top
    //statement if not traingle
    if (type != "triangle") {
        for (int x = 0; x < length + 4; x++) {
            finalText += "-";
        }
    }

    //statement if triangle (cause tip)
    else {

        //gets the spacing
        for (int x = 0; x < length + 2; x++) {
            finalText += "|";
            for (int y = 0; y < x; y++) {
                finalText += " ";
            }
            finalText += "\\";

            //cuts off the final new line
            if (length != x - 1) {
                finalText += "\n";
            }
        }
    }
    finalText += "\n";

    //middle
    for (int lines = 0; lines < phrases.size(); lines++) {

        //left flush
        if (type == "flush_left") {
            extraLength = 0;
            finalText = left(phrases[lines],length,finalText);
        }

        //right flush
        if (type == "flush_right") {
            extraLength = 0;
            finalText = right(phrases[lines],length,finalText);    
        }

        //justify
        if (type == "full_justify") {
            extraLength = 0;
            finalText = justify(phrases[lines],length,finalText, phrases);    
        }

        //trapezoid
        if (type == "trapezoid") {
            finalText = trapezoid(phrases[lines],length,finalText,extraLength);
            extraLength++;
        }

        //triangle
        if (type == "triangle") {
            finalText = triangle(phrases[lines],length,finalText,extraLength);
            extraLength++;
        }

    }

    //adjust for triangle and trapezoid (bottom is a new line and therefore gains length)
    if (type == "triangle" || type == "trapezoid") {
        extraLength -= 2;
    }

    //bottom
    for (int x = 0; x < length + 4 + extraLength; x++) {
        finalText += "-";
    }


    //give to output
    output << finalText;
    
}