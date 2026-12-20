//includes
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
#include "player.h"
#include "team.h"
#include "penal.h"
#include <algorithm>

//PlayerTeam maker
std::vector<std::string> playerTeamCreate(std::vector<std::string> text, std::vector<std::string> teams, std::string tempString, std::vector<std::string> playerTeam) {
    for (unsigned int x = 0; x < text.size(); x++) {

        //finds the word 'at' between team names
        if (text[x] == "at" || text[x] == "vs.") {
            teams.push_back(text[x-1]);
            teams.push_back(text[x+1]);
        }

        //creates tempString ("PLAYER TEAM") and pushed it into playerTeam
        if ((text[x] == "goal" || text[x] == "penalty") && text[x+1] != "BENCH") {
            tempString = text[x+1] + " " + text[x-1];
            playerTeam.push_back(tempString);
        }

        //assist checks
        if (text[x] == ")" && text[x-2] == "(") {
            tempString = text[x-1] + " " + text[x-5];
            playerTeam.push_back(tempString);
        }
        if (text[x] == ")" && text[x-3] == "(") {
            tempString = text[x-1] + " " + text[x-6];
            playerTeam.push_back(tempString);
            tempString = text[x-2] + " " + text[x-6];
            playerTeam.push_back(tempString);
        }
        if (text[x] == ")" && text[x-4] == "(") {
            tempString = text[x-1] + " " + text[x-7];
            playerTeam.push_back(tempString);
            tempString = text[x-2] + " " + text[x-7];
            playerTeam.push_back(tempString);
            tempString = text[x-3] + " " + text[x-7];
            playerTeam.push_back(tempString);
        }

    }
    return playerTeam;
}

//gets the max length for players and team
int getMax(std::string text,long unsigned int max) {
    if (text.size() > max) {
        max = text.size();
    }
    return max;
}

//main
int main(int argc, char* argv[]) {
    
    //errors
    if (argc > 4) {
        std::cerr << "Too many arguments." << std::endl;
    }
    else if (argc < 4) {
        std::cerr << "Too few arguments." << std::endl;
    }

    //inputs
    std::ifstream input (argv[1]);
    std::ofstream output (argv[2]);
    std::string dataType = argv[3];

    //input errors
    if (input.is_open() == false) {
        std::cerr << "Could not open file." << std::endl;
    }
    if (dataType != "--team_stats" && dataType != "--player_stats" && dataType != "--custom_stats") {
        std::cerr << "Invalid data type." << std::endl;
    }

    //variables
    std::string word;
    std::vector<std::string> text;
    std::vector<std::string> players;
    std::vector<std::string> teams;
    std::vector<std::string> playerTeam;
    std::string tempString;
    std::vector<std::string> teamList;

    //put the text into a vector of words
    while (input >> word) {
        text.push_back(word);
    }

    //makes vector of players and teams
    playerTeam = playerTeamCreate(text, teams, tempString, playerTeam);

    //sort playerTeam and get rid of copies
    sort(playerTeam.begin(),playerTeam.end());
    playerTeam.erase(unique(playerTeam.begin(),playerTeam.end()),playerTeam.end());

    //splits playerTeams into list of players, list of their teams, and list of total teams
    for (long unsigned int x = 0; x < playerTeam.size(); x++) {
        players.push_back(playerTeam[x].substr(0,playerTeam[x].find(' ')));
        teams.push_back(playerTeam[x].substr(playerTeam[x].find(' ')+1,playerTeam[x].size()-1));
        teamList.push_back(playerTeam[x].substr(playerTeam[x].find(' ')+1,playerTeam[x].size()-1));
    }

    //removes duplicates in teams
    sort(teams.begin(),teams.end());
    teams.erase(unique(teams.begin(),teams.end()),teams.end());

    //creates a vector for the Player class to use
    std::vector<Player> playerStats;
    playerStats.resize(players.size());

    //creates a vector for the Team class to use
    std::vector<Team> teamStats;
    teamStats.resize(teams.size());

    //creates a vector for the NamePenal class to use
    std::vector<NamePenal> nameStats;
    nameStats.resize(players.size());

    //sets initial data (player name and team)
    for (unsigned int x = 0; x < players.size(); x++) {

        //sets player name
        playerStats[x].setName(players[x]);
        nameStats[x].setName(players[x]);
        playerStats[x].setTeam(teamList[x]);

    }

    //sets initial data (team name)
    for (unsigned int x = 0; x < teams.size(); x++) {
        teamStats[x].setTeam(teams[x]);
    }

    //scoring counter for player stats
    for (unsigned int x = 0; x < text.size(); x++) {
        for (unsigned int y = 0; y < players.size(); y++) {

            //if plauer and team match up
            if (text[x] == players[y] && text[x-2] == teamList[y]) {

                //add goal if goal
                if (text[x-1] == "goal") {
                    playerStats[y].addGoals();
                }

                //add penality if penality
                else if (text[x-1] == "penalty") {
                    playerStats[y].addPenalties();
                    nameStats[y].addPenal();
                }
            }

            //checks for assists and add
            else if (text[x] == players[y]){
                if (text[x-1] == "(" && text[x-4] == teamList[y]) {
                    playerStats[y].addAssists(); 
                }
                if (text[x-2] == "(" && text[x-5] == teamList[y]) {
                    playerStats[y].addAssists(); 
                }
                if (text[x-3] == "(" && text[x-6] == teamList[y]) {
                    playerStats[y].addAssists(); 
                }
            }
        }
    }

    //scoring counter for team stats
    for (unsigned int x = 0; x < text.size(); x++) {

        //getting total goals
        if (text[x] == "FINAL") {

            //team 1
            for (unsigned int team1 = 0; team1 < teams.size(); team1++) {

                //team 2
                for (unsigned int team2 = 0; team2 < teams.size(); team2++) {

                    //checks if teams are correct and stores and adds scores
                    if (teams[team1] == text[x+1] && teams[team2] == text[x+3]) {
                        int score1 = stoi(text[x+2]);
                        int score2 = stoi(text[x+4]);
                        teamStats[team1].addGoal(score1);
                        teamStats[team2].addGoal(score2);

                        //win/lose/tie conditions
                        if (score1 > score2) {
                            teamStats[team1].addWin();
                            teamStats[team2].addLose();
                        }
                        else if (score1 < score2) {
                            teamStats[team1].addLose();
                            teamStats[team2].addWin();
                        }
                        else if (score1 == score2) {
                            teamStats[team1].addTie();
                            teamStats[team2].addTie();
                        }
                    }
                }
            }
        }

        //getting penalties
        if (text[x] == "penalty") {
            for (unsigned int y = 0; y < teams.size(); y++) {
                if (text[x-1] == teams[y]) {
                    teamStats[y].addPenal();
                }
            }
        }
    }

    //gets longest team name
    long unsigned int playerMax = 0;
    for (unsigned int x = 0; x < players.size(); x++) {
        playerMax = getMax(players[x], playerMax);
    }

    //gets longest team name
    long unsigned int teamMax = 0;
    for (unsigned int x = 0; x < teams.size(); x++) {
        teamMax = getMax(teams[x], teamMax);
    }

    //sort
    std::sort(playerStats.begin(),playerStats.end(),PlayerSort);
    std::sort(teamStats.begin(),teamStats.end(),TeamSort);
    std::sort(nameStats.begin(),nameStats.end(),PenalSort);
   
    //printing
    //if they want player stats
    if (dataType == "--player_stats") {

        //header
        output << "Player Name";
        output << std::setw(playerMax-5) << "Team";
        output << std::setw(teamMax + 4) << "Goals";
        output << std::setw(9) << "Assists"; 
        output << std::setw(11) << "Penalties" << std::endl;
        for (unsigned int x = 0; x < players.size(); x++) {

            //lists
            output << playerStats[x].getName();
            output << std::setw(playerMax + 2 - playerStats[x].getName().size() + playerStats[x].getTeam().size()) << playerStats[x].getTeam();
            output << std::setw(teamMax + 8 - playerStats[x].getTeam().size()) << playerStats[x].getGoals();
            output << std::setw(9) << playerStats[x].getAssists();
            output << std::setw(11) << playerStats[x].getPenalties() << std::endl;
            
        }
    }

    //if they want team stats
    if (dataType == "--team_stats") {

        //header
        output << "Team Name"; 
        output << std::setw(teamMax - 4 ) << "W"; 
        output << std::setw(4) << "L"; 
        output << std::setw(4) << "T"; 
        output << std::setw(7) << "Win%"; 
        output << std::setw(7) << "Goals"; 
        output << std::setw(11) << "Penalties" << std::endl;
        for (unsigned int x = 0; x < teams.size(); x++) {

            //lists
            output << teamStats[x].getTeam();
            output << std::setw(teamMax + 5 - teamStats[x].getTeam().size()) << teamStats[x].getWin();
            output << std::setw(4) << teamStats[x].getLose();
            output << std::setw(4) << teamStats[x].getTie();
            output << std::setw(7) << std::setprecision(2) << std::fixed << teamStats[x].getPerc();
            output << std::setw(7) << teamStats[x].getGoal();
            output << std::setw(11) << teamStats[x].getPenal() << std::endl;
            
        }
    }

    //if they want penalty per name length stats... for some reason
    if (dataType == "--custom_stats") {

        //header
        output << "Player Name";
        output << std::setw(playerMax-7) << "Length";
        output << std::setw(11) << "Penalties";
        output << std::setw(6) << "P2N%" << std::endl;
        for (unsigned int x = 0; x < players.size(); x++) {

            //lists
            output << nameStats[x].getName();
            output << std::setw(playerMax + 4 - nameStats[x].getName().size()) << nameStats[x].getLength();
            output << std::setw(11) << nameStats[x].getPenal();
            output << std::setw(6) << std::setprecision(2) << std::fixed << nameStats[x].setPerc() << std::endl;
            
        }
    }
    
}