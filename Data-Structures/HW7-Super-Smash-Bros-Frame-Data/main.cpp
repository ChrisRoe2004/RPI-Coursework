#include <string>
#include <iostream>
#include <fstream>
#include <map>
#include <set>
#include <algorithm>
#include "fighter.h"

//You may add additional typedefs, includes, etc. up here

//This is the only array you are allowed to have in your program.
const std::string move_names[7] = {"jab", "forward-tilt", "up-tilt", "down-tilt", "forward-smash", "up-smash", "down-smash"};

//Feel free to put forward declarations here


int main(int argc, char** argv){

	//variables
	std::string word;
	int wordCount = 0;
	std::string name;
	int jab;
	int sTilt;
	int uTilt;
	int dTilt;
	int sSmash;
	int uSmash;
	int dSmash;

	//maps and sets
	std::map<std::string,std::set<int>> totalNumbers;
	std::set<std::string> allCharacters;
	std::map<std::string,std::map<int, std::set<std::string>>> moveMap;
	std::map<std::string, int> fastMoves;
	fastMoves["jab"] = 0;
	fastMoves["sTilt"] = 0;
	fastMoves["uTilt"] = 0;
	fastMoves["dTilt"] = 0;
	fastMoves["sSmash"] = 0;
	fastMoves["uSmash"] = 0;
	fastMoves["dSmash"] = 0;
	std::map<std::string, int> slowMoves;
	slowMoves["jab"] = 1000000000;
	slowMoves["sTilt"] = 1000000000;
	slowMoves["uTilt"] = 1000000000;
	slowMoves["dTilt"] = 1000000000;
	slowMoves["sSmash"] = 1000000000;
	slowMoves["uSmash"] = 1000000000;
	slowMoves["dSmash"] = 1000000000;
	std::string type;
	std::string info1;
	std::string info2;
	std::map<std::string, Fighter> fighterMap;

	// Argument parsing
	if(argc != 4){
		std::cerr << "Proper usage is " << argv[0] << " [database file] [input file] [output file]" << std::endl;
		return -1;
	}

	std::ifstream dbfile(argv[1]);
	if(!dbfile){
		std::cerr << "Failed to open database " << argv[1] << " for reading." << std::endl;
		return -1;
	}

	std::ifstream infile(argv[2]);
	if(!infile){
		std::cerr << "Failed to open input " << argv[2] << " for reading." << std::endl;
		return -1;
	}

	std::ofstream outfile(argv[3]);
	if(!outfile){
		std::cerr << "Failed to open output " << argv[3] << " for writing." << std::endl;
		return -1;
	}

	///////Fill in the rest of main below:

	//sets all the stats
	while (dbfile >> word) {

		//skips first line
		if (wordCount > 7) {

			//if name
			if (wordCount%8 == 0) {
				name = word;
				allCharacters.insert(name);
			}

			//if jab
			else if (wordCount%8 == 1) {
				jab = std::stoi(word);
				totalNumbers["jab"].insert(jab);
				if (jab > fastMoves["jab"]) {
					fastMoves["jab"] = jab;
				}
				if (jab < slowMoves["jab"]) {
					slowMoves["jab"] = jab;
				}
			}

			//if forward-tilt
			else if (wordCount%8 == 2) {
				sTilt = std::stoi(word);
				totalNumbers["sTilt"].insert(sTilt);
				if (sTilt > fastMoves["sTilt"]) {
					fastMoves["sTilt"] = sTilt;
				}
				if (sTilt < slowMoves["sTilt"]) {
					slowMoves["sTilt"] = sTilt;
				}
			}

			//if up-tilt
			else if (wordCount%8 == 3) {
				uTilt = std::stoi(word);
				totalNumbers["uTilt"].insert(uTilt);
				if (uTilt > fastMoves["uTilt"]) {
					fastMoves["uTilt"] = uTilt;
				}
				if (uTilt < slowMoves["uTilt"]) {
					slowMoves["uTilt"] = uTilt;
				}
			}

			//if down-tilt
			else if (wordCount%8 == 4) {
				dTilt = std::stoi(word);
				totalNumbers["dTilt"].insert(dTilt);
				if (dTilt > fastMoves["dTilt"]) {
					fastMoves["dTilt"] = dTilt;
				}
				if (dTilt < slowMoves["dTilt"]) {
					slowMoves["dTilt"] = dTilt;
				}
			}

			//if forward-smash
			else if (wordCount%8 == 5) {
				sSmash = std::stoi(word);
				totalNumbers["sSmash"].insert(sSmash);
				if (sSmash > fastMoves["sSmash"]) {
					fastMoves["sSmash"] = sSmash;
				}
				if (sSmash < slowMoves["sSmash"]) {
					slowMoves["sSmash"] = sSmash;
				}
			}

			//if up-smash
			else if (wordCount%8 == 6) {
				uSmash = std::stoi(word);
				totalNumbers["uSmash"].insert(uSmash);
				if (uSmash > fastMoves["uSmash"]) {
					fastMoves["uSmash"] = uSmash;
				}
				if (uSmash < slowMoves["uSmash"]) {
					slowMoves["uSmash"] = uSmash;
				}
			}

			//if down-smash
			else if (wordCount%8 == 7) {
				dSmash = std::stoi(word);
				totalNumbers["dSmash"].insert(dSmash);
				if (dSmash > fastMoves["dSmash"]) {
					fastMoves["dSmash"] = dSmash;
				}
				if (dSmash < slowMoves["dSmash"]) {
					slowMoves["dSmash"] = dSmash;
				}

				//creates fighter class object
				Fighter fighter;
				fighter.setJab(jab);
				fighter.setSTilt(sTilt);
				fighter.setUTilt(uTilt);
				fighter.setDTilt(dTilt);
				fighter.setSSmash(sSmash);
				fighter.setUSmash(uSmash);
				fighter.setDSmash(dSmash);
				fighterMap[name] = fighter;
				
			}
		}

		//iterate through
		wordCount++;
	}

	//set a temporary map
	std::map<int, std::set<std::string>> tempMap;

	//sets all the characters to their frame count
	//essentially it goes move->frameCount->player
	for (std::string x : allCharacters) {
		tempMap[fighterMap[x].getDSmash()].insert(x);
	}
	moveMap["down-smash"] = tempMap;

	//clear the map
	tempMap.clear();

	//repeat for each move
	for (std::string x : allCharacters) {
		tempMap[fighterMap[x].getDTilt()].insert(x);
	}
	moveMap["down-tilt"] = tempMap;
	tempMap.clear();
	for (std::string x : allCharacters) {
		tempMap[fighterMap[x].getSSmash()].insert(x);
	}
	moveMap["forward-smash"] = tempMap;
	tempMap.clear();
	for (std::string x : allCharacters) {
		tempMap[fighterMap[x].getSTilt()].insert(x);
	}
	moveMap["forward-tilt"] = tempMap;
	tempMap.clear();
	for (std::string x : allCharacters) {
		tempMap[fighterMap[x].getJab()].insert(x);
	}
	moveMap["jab"] = tempMap;
	tempMap.clear();
	for (std::string x : allCharacters) {
		tempMap[fighterMap[x].getUSmash()].insert(x);
	}
	moveMap["up-smash"] = tempMap;
	tempMap.clear();
	for (std::string x : allCharacters) {
		tempMap[fighterMap[x].getUTilt()].insert(x);
	}
	moveMap["up-tilt"] = tempMap;
	
	//remove word count before next while loop
	wordCount = 0;

	//get and execute the commands
	while (infile >> word) {

		//gets the command type
		if (wordCount%3 == 0) {
			type = word;
		}

		//gets the first bit of info
		else if (wordCount%3 == 1) {
			info1 = word;
		}

		//gets the rest
		else if (wordCount%3 == 2) {
			info2 = word;

			//if -q
			if (type == "-q") {

				//if character invalid
				if (allCharacters.find(info1) == allCharacters.end()) {
					outfile << "Invalid character name: " << info1 
					<< std::endl << std::endl;
					wordCount++;
					continue;
				}

				//if move invalid
				if (moveMap.find(info2) == moveMap.end() && info2 != "all") {
					outfile << "Invalid move name: " << info2
					<< std::endl << std::endl;
					wordCount++;
					continue;
				}

				//if all moves
				if (info2 == "all") {

					//output all commands and their frame count
					outfile << info1 << " down-smash: " 
					<< fighterMap[info1].getDSmash() << std::endl;
					outfile << info1 << " down-tilt: " 
					<< fighterMap[info1].getDTilt() << std::endl;
					outfile << info1 << " forward-smash: " 
					<< fighterMap[info1].getSSmash() << std::endl;
					outfile << info1 << " forward-tilt: " 
					<< fighterMap[info1].getSTilt() << std::endl;
					outfile << info1 << " jab: " 
					<< fighterMap[info1].getJab() << std::endl;
					outfile << info1 << " up-smash: " 
					<< fighterMap[info1].getUSmash() << std::endl;
					outfile << info1 << " up-tilt: " 
					<< fighterMap[info1].getUTilt() << std::endl;
				}

				//do the same as above, but individually
				else if (info2 == "down-smash") {
					outfile << info1 << " down-smash: " 
					<< fighterMap[info1].getDSmash() << std::endl;
				}
				else if (info2 == "down-tilt") {
					outfile << info1 << " down-tilt: " 
					<< fighterMap[info1].getDTilt() << std::endl;
				}
				else if (info2 == "forward-smash") {
					outfile << info1 << " forward-smash: " 
					<< fighterMap[info1].getSSmash() << std::endl;
				}
				else if (info2 == "forward-tilt") {
					outfile << info1 << " forward-tilt: " 
					<< fighterMap[info1].getSTilt() << std::endl;
				}
				else if (info2 == "jab") {
					outfile << info1 << " jab: " 
					<< fighterMap[info1].getJab() << std::endl;
				}
				else if (info2 == "up-smash") {
					outfile << info1 << " up-smash: " 
					<< fighterMap[info1].getUSmash() << std::endl;
				}
				else if (info2 == "up-tilt") {
					outfile << info1 << " up-tilt: " 
					<< fighterMap[info1].getUTilt() << std::endl;
				}
				outfile << std::endl;
			}

			//if -d
			else if (type == "-d") {

				//check for invalid move
				if (moveMap.find(info1) == moveMap.end()) {
					outfile << "Invalid move name: " << info1
					<< std::endl << std::endl;
					wordCount++;
					continue;
				}

				//initial print
				outfile << "-d " << info1 << " " << info2 << std::endl;

				//go through all the characters
				for (std::string x : allCharacters) {

					//each checks to see if the move is correct
					//and if the info matches
					if (info1 == "down-smash" && 
					fighterMap[x].getDSmash() == stoi(info2)) {
						outfile << x << std::endl;
					}
					else if (info1 == "down-tilt" && 
						fighterMap[x].getDTilt() == stoi(info2)) {
						outfile << x << std::endl;
					}
					else if (info1 == "forward-smash" && 
					fighterMap[x].getSSmash() == stoi(info2)) {
						outfile << x << std::endl;
					}
					else if (info1 == "forward-tilt" && 
					fighterMap[x].getSTilt() == stoi(info2)) {
						outfile << x << std::endl;
					}
					else if (info1 == "jab" && 
					fighterMap[x].getJab() == stoi(info2)) {
						outfile << x << std::endl;
					}
					else if (info1 == "up-smash" && 
					fighterMap[x].getUSmash() == stoi(info2)) {
						outfile << x << std::endl;
					}
					else if (info1 == "up-tilt" && 
					fighterMap[x].getUTilt() == stoi(info2)) {
						outfile << x << std::endl;
					}
				}
				outfile << std::endl;
			}

			//if -f
			else if (type == "-f") {

				//checks if valid move
				if (moveMap.find(info1) == moveMap.end()) {
					outfile << "Invalid move name: " << info1
					<< std::endl << std::endl;
					wordCount++;
					continue;
				}

				//initial print
				outfile << "-f " << info1 << " " << info2 << std::endl;

				//set a limit counter
				int limit = 0;

				//set iterator
				std::map<int,std::set<std::string>>::iterator it;

				//go through each number and then character
				for (it = moveMap[info1].begin(); it != moveMap[info1].end(); it++) {
					for (std::string charName : it->second) {

						//if limit is reached, break
						if (limit >= stoi(info2)) {
							break;
						}
						limit++;
						outfile << charName << " " << it->first << std::endl;
						

					}
				}
				outfile << std::endl;
			}

			//if -s
			else if (type == "-s") {

				//invalid move check
				if (moveMap.find(info1) == moveMap.end()) {
					outfile << "Invalid move name: " << info1
					<< std::endl << std::endl;
					wordCount++;
					continue;
				}

				//initial print
				outfile << "-s " << info1 << " " << info2 << std::endl;

				//set a lomit counter
				int limit = 0;

				//set iterator
				std::map<int,std::set<std::string>>::reverse_iterator it;

				//go through each frame count and character
				for (it = moveMap[info1].rbegin(); it != moveMap[info1].rend(); ++it) {
					for (std::string charName : it->second) {

						//if limit is rreached, break
						if (limit >= stoi(info2)) {
							break;
						}
						limit++;
						outfile << charName << " " << it->first << std::endl;
						

					}
				}
				outfile << std::endl;
			}
		}
		wordCount++;
	}
	return 0;
}
