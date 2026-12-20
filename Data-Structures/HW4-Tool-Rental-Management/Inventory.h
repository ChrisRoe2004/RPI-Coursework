#ifndef __Inventory_h_
#define __Inventory_h_

#include <string>

class Inventory {
    public:
        Inventory(int aID, int aQuant,std::string aName);

        //ACCESSORS
        int getID() const {
            return ID;
        }
        std::string getName() const {
            return name;
        }
        int getQuant() const {
            return quant;
        }

        //MODIFIERS
        bool rentItem(int amount) {
            if (quant - amount >= 0) {
                quant -= amount;
                return true;
            }
            return false;
        }
        void returnItem(int amount) {
            quant += amount;
        }
    
    
    private:
        int ID;
        int quant;
        std::string name;

};
#endif