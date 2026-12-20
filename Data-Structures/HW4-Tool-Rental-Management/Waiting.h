#ifndef __Waiting_h_
#define __Waiting_h_

#include <string>

class Waiting {
    public:
        Waiting(std::string aType, int aID, std::string aName, int aQuant, int aItem);
        
        //ACCESSORS
        std::string getType() const {
            return type;
        }
        int getID() const {
            return ID;
        }
        std::string getName() const {
            return name;
        }
        int getItem() const {
            return item;
        }
        int getQuant() const {
            return quant;
        }

    private:
        std::string type;
        int ID;
        std::string name;
        int item;
        int quant;

};

#endif