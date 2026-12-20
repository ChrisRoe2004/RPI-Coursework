#ifndef __team_h_
#define __team_h_

#include <string>

class Team {
    public:
        Team();
        Team(std::string aTeam, int aWin, int aTie, int aLose, double aPerc, int aGoal, int aPenal);

        //ACCESSORS
        std::string getTeam() const;
        int getWin() const;
        int getTie() const;
        int getLose() const;
        float getPerc() const;
        int getGoal() const;
        int getPenal() const;

        //MODIFIERS
        void setTeam(std::string t);
        void addWin();
        void addTie();
        void addLose();
        void setPerc();
        void addGoal(int g);
        void addPenal();
     
    private:
        std::string team;
        int win;
        int tie;
        int lose;
        int perc;
        int goal;
        int penal;

};
bool TeamSort(const Team& t1, const Team& t2);

#endif