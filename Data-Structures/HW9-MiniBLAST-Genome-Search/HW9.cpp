//includes
#include <string>
#include <fstream>
#include <iostream>
#include <math.h>
#include "hash.h"

//query, obtains and prints from a pointer to a location
void query(std::pair<std::string,std::vector<int>>* p,
 const std::string& DNA, int dif, const std::string& genome) {

    //getting vectors
    std::vector<std::vector<std::string>> groups;
    std::vector<std::string> groupings;

    //goes through each location
    for (unsigned int x = 0; x < p->second.size(); x++) {

        if (p->second[x] < 0 || static_cast<size_t>(p->second[x]) > genome.size() ||
            DNA.size() > genome.size() - p->second[x]) continue;

        //clears the groupings
        groupings.clear();

        //get the variables set
        std::string currentStrand = "";
        int currentDiff = 0;
        bool failed = false;

        //pushback the location
        groupings.push_back(std::to_string(p->second[x]));

        //cross checks the strand to the DNA
        for (unsigned int y = 0; y < DNA.size(); y++) {

            //adds to the current strand
            currentStrand += genome[p->second[x]+y];

            //add to dufferences 
            if (genome[p->second[x]+y] != DNA[y]) {
                currentDiff++;
            }

            //fail check
            if (currentDiff > dif) {
                failed = true;
                break;
            }
        }

        //if didnt fail, push back all and push back to groups
        if (failed == false) {
            groupings.push_back(std::to_string(currentDiff));
            groupings.push_back(currentStrand);
            groups.push_back(groupings);
        }

        
    }

    //if nothing in groups, print No Match
    if (groups.size() == 0) {
        std::cout << "No Match" << std::endl;
    }

    //else print what is needed
    else {
        for (unsigned int x = 0; x < groups.size(); x++) {
            std::cout << groups[x][0] << " " << groups[x][1] 
            << " " << groups[x][2] << std::endl;
        }
    }
}

int main () {

    //set things that need to be set
    std::string command = "";
    int tableSize = 100;
    float occ = 0.5;
    int kmer = 0;
    int m;
    std::string DNA;
    std::string genome;
    std::string words;
    ds_hashset hashTable(100);

    //while the command isn't quit
    while (std::cin >> command && command != "quit") {

        //get command


        //if geonome
        if (command == "genome") {
            std::string file;
            std::cin >> file;
            std::ifstream input(file);
            if (!input) { std::cerr << "Cannot open genome file\n"; return 1; }
            genome.clear();
            kmer = 0;
            while (input >> words) {
                genome += words;
            }

        }

        //if table_size
        else if (command == "table_size") {
            if (!(std::cin >> tableSize) || tableSize <= 0) return 1;
        }

        //if occupancy
        else if (command == "occupancy") {
            if (!(std::cin >> occ) || !(occ > 0 && occ < 1)) return 1;
            hashTable.occupancy = occ;
        }

        //if kmer
        else if (command == "kmer") {
            if (!(std::cin >> kmer) || kmer <= 0) return 1;
            hashTable = ds_hashset(tableSize);
            hashTable.occupancy = occ;
            if (static_cast<size_t>(kmer) > genome.size()) continue;

            //start hashing and inserting
            for (unsigned int x = 0; x <= genome.size() - kmer; x++) {
                std::string tempStrand = "";
                for (unsigned int y = 0; y < kmer; y++){
                    tempStrand += genome[x+y];
                }
                hashTable.insert(x, tempStrand);
            }
        }

        //if query
        else if (command == "query") {
            std::string strand = "";
            if (!(std::cin >> m >> DNA) || m < 0) return 1;
            std::cout << "Query: " << DNA << std::endl;
            
            if (kmer <= 0 || DNA.size() < static_cast<size_t>(kmer)) {
                std::cout << "No Match" << std::endl;
                continue;
            }

            //create the strand
            for (unsigned int x = 0; x < kmer; x++) {
                strand += DNA[x];
            }

            //if it can find a location, do a query
            if (hashTable.find(strand) != nullptr) {
                query(hashTable.find(strand), DNA, m, genome);
            }

            //else
            else {
                std::cout << "No Match" << std::endl;
            }

            

        }
    }

    //if quit is the command return
    return 0;
}