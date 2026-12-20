#include "penal.h"
#include <iostream>
#include <string>

NamePenal::NamePenal() { //default
    name = "";
    length = 0;
    penal = 0;
    perc = 0;
}
NamePenal::NamePenal(std::string aName, int aLength, int aPenal, float aPerc) { //new
    name = aName;
    length = aLength;
    penal = aPenal;
    perc = aPerc;
}

//return name
std::string NamePenal::getName() const {
    return name;
}

//gets length
int NamePenal::getLength() {

    //variable of non char charcaters
    int nonChar = 0;

    //goes through each letter and adds 1 to nonChar
    for (long unsigned int x = 0; x < name.size(); x++) {
        if (name[x] == '_' || name[x] == '.' || name[x] == '-') {
            nonChar += 1;
        }
    }

    //if contains an ASCII character, compensate for it
    if (name.find('#') < name.size()) {
        nonChar += 5;
    }

    //gets and returns length
    length = (name.size() - nonChar);
    return length;
}

//return penalties
int NamePenal::getPenal() const {
    return penal;
}

//returns percent of penalties to length
float NamePenal::setPerc() {
    
    float p = penal;
    float l = length;

    perc = p/l;
    return perc;
}

//sets name
void NamePenal::setName(std::string n) {
    name = n;
}

//adds penalties
void NamePenal::addPenal() {
    penal += 1;
}

//sorting
bool PenalSort(const NamePenal& n1, const NamePenal& n2) {
    
    //length variables
    int l1;
    int l2;

    //getting name 1 length
    int nonChar1 = 0;
    for (long unsigned int x = 0; x < n1.getName().size(); x++) {
        if (n1.getName()[x] == '_' || n1.getName()[x] == '.' || n1.getName()[x] == '-') {
            nonChar1 += 1;
        }
    }
    if (n1.getName().find('#') < n1.getName().size()) {
        nonChar1 += 5;
    }
    l1 = (n1.getName().size() - nonChar1);

    //getting name 2 length
    int nonChar2 = 0;
    for (long unsigned int x = 0; x < n2.getName().size(); x++) {
        if (n2.getName()[x] == '_' || n2.getName()[x] == '.' || n2.getName()[x] == '-') {
            nonChar2 += 1;
        }
    }
    if (n2.getName().find('#') < n2.getName().size()) {
        nonChar2 += 5;
    }
    l2 = (n2.getName().size() - nonChar2);
    
    //sorting
    if (n1.getPenal() > n2.getPenal()) {
        return true;
    }
    else if (n1.getPenal() == n2.getPenal()) {
        if (l1 < l2) {
        return true;
        }
        else if (l1 == l2) {
            if (n1.getName() < n2.getName()) {
                return true;
            }
        }
    }
    return false;
}