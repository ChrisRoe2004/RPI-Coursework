#include "team.h"
#include <iostream>
#include <string>

Team::Team() { //default
    team = "";
    win = 0;
    tie = 0;
    lose = 0;
    goal = 0;
    penal = 0;

}
Team::Team(std::string aTeam, int aWin, int aTie, int aLose, double aPerc, int aGoal, int aPenal) { //new
    team = aTeam;
    win = aWin;
    tie = aTie;
    lose = aLose;
    perc = aPerc;
    goal = aGoal;
    penal = aPenal;
}

//return team name
std::string Team::getTeam() const {
    return team;
}

//return wins
int Team::getWin() const {
    return win;
}

//return ties
int Team::getTie() const {
    return tie;
}

//return losses
int Team::getLose() const {
    return lose;
}

//gets win%
float Team::getPerc() const {
    return (win + tie*0.5)/(win + lose + tie);
}

//return goals
int Team::getGoal() const {
    return goal;
}

//return penalties
int Team::getPenal() const {
    return penal;
}

//set team name
void Team::setTeam(std::string t) {
    team = t;
}

//add win
void Team::addWin() {
    win += 1;
}

//add tie
void Team::addTie() {
    tie += 1;
}

//add loss
void Team::addLose() {
    lose += 1;
}

//set win percentage
void Team::setPerc() {
    perc = (win + tie*0.5)/(win + tie + lose);
}

//add goal
void Team::addGoal(int g) {
    goal += g;
}

//add penalty
void Team::addPenal() {
    penal += 1;
}

//sorting
bool TeamSort(const Team& t1, const Team& t2) {
    if (t1.getPerc() > t2.getPerc()) {
        return true;
    }
    else if (t1.getPerc() == t2.getPerc()) {
        if (t1.getGoal() > t2.getGoal()) {
        return true;
        }
        else if (t1.getGoal() == t2.getGoal()) {
            if (t1.getTeam() < t2.getTeam()) {
                return true;
            }
        }
    }
    return false;
}