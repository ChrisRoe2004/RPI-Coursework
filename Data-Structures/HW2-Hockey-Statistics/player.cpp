#include "player.h"
#include <iostream>
#include <string>

Player::Player() { //default
    name = "";
    team = "";
    goals = 0;
    assists = 0;
    penalties = 0;

}
Player::Player(std::string aName, std::string aTeam, int aGoals, int aAssists, int aPenalties) { //new
    name = aName;
    team = aTeam;
    goals = aGoals;
    assists = aAssists;
    penalties = aPenalties;
}

//return name
std::string Player::getName() const {
    return name;
}

//return team
std::string Player::getTeam() const {
    return team;
}

//return goals
int Player::getGoals() const {
    return goals;
}

//return assists
int Player::getAssists() const {
    return assists;
}

//return penalties
int Player::getPenalties() const {
    return penalties;
}

//set name
void Player::setName(std::string n) {
    name = n;
}

//set team
void Player::setTeam(std::string t) {
    team = t;
}

//add goal
void Player::addGoals() {
    goals += 1;
}

//add assist
void Player::addAssists() {
    assists += 1;
}

//add penalty
void Player::addPenalties() {
    penalties += 1;
}

//sorting
bool PlayerSort(const Player& p1, const Player& p2) {
    if ((p1.getGoals() + p1.getAssists()) > (p2.getGoals() + p2.getAssists())){
        return true;
    }
    else if ((p1.getGoals() + p1.getAssists()) == (p2.getGoals() + p2.getAssists())) {
        if (p1.getPenalties() < p2.getPenalties()) {
            return true;
        }
        else if (p1.getPenalties() == p2.getPenalties()) {
            if (p1.getName() < p2.getName()) {
                return true;
            }
        }
    }
    return false;
}