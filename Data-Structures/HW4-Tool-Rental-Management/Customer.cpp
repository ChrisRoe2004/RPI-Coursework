#include "Customer.h"

Customer::Customer(int aID, std::string aPre,std::string aType,int aTime,
        int aQuant,int aItem,std::string aName) {
    ID = aID;
    type = aType;
    time = aTime;
    quant = aQuant;
    item = aItem;
    name = aName;
    pre = aPre;
}