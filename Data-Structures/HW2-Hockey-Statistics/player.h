#ifndef __player_h_
#define __player_h_

#include <string>

class Player {
    public:
        Player();
        Player(std::string aName, std::string aTeam, int aGoals, int aAssists, int aPenalties);

        //ACCESSORS
        std::string getName() const;
        std::string getTeam() const;
        int getGoals() const;
        int getAssists() const;
        int getPenalties() const;

        //MODIFIERS
        void setName(std::string n);
        void setTeam(std::string t);
        void addGoals();
        void addAssists();
        void addPenalties();
    
    private:
        std::string name;
        std::string team;
        int goals;
        int assists;
        int penalties;

};

bool PlayerSort(const Player& p1, const Player& p2);

#endif