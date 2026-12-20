#ifndef __Customer_h_
#define __Customer_h_

#include <string>

class Customer {
    public:
        Customer(int aID, std::string aPre,std::string aType,int aTime,
        int aQuant, int aItem,std::string aName);
        
        //ACCESSORS
        std::string getName() const {
            return name;
        }
        int getTime() const {
            return time;
        }
        int getQuant() const {
            return quant;
        }
        int getItem() const {
            return item;
        }
        int getID() const {
            return ID;
        }
        std::string getType() const {
            return type;
        }
        std::string getPre() const {
            return pre;
        }
        

    private:
        std::string name;
        int ID;
        std::string type;
        int item;
        int time;
        int quant;
        std::string pre;

};

#endif