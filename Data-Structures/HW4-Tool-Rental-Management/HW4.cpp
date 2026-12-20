//libraries
#include <iostream>
#include <string>
#include <vector>
#include <cstring>
#include <fstream>
#include <sstream>
#include <list>
#include <iomanip>
#include "Customer.h"
#include "Inventory.h"
#include "Waiting.h"

int main (int argc, char* argv[]) {
    
    //cerr
    if (argc > 5) {
        std::cerr << "Too many arguments" << std::endl;
    }
    if (argc < 5) {
        std::cerr << "Too few arguments" << std::endl;
    }

    //files
    std::ifstream invIn (argv[1]);
    std::ofstream invOut (argv[3]);
    std::ifstream cusIn (argv[2]);
    std::ofstream cusOut (argv[4]);

    //lists
    std::list<Customer> cusList;
    std::list<Inventory> invList;
    std::list<Waiting> waitList;
    std::list<std::string> invText;
    std::list<std::string> cusText;
    std::list<std::string>::iterator it;
    std::list<Inventory>::iterator invIt;
    std::list<Customer>::iterator cusIt;
    std::list<Waiting>::iterator waitIt;

    //variables
    std::string word;

    //text sets
    while (invIn >> word) {
        invText.push_back(word);
    }
    while (cusIn >> word) {
        cusText.push_back(word);
    }

    //set inventory
    unsigned int x = 0;

    //loop throug invText
    for (it = invText.begin(); it != invText.end(); it++, x++) {

        //if its the first in a row
        if (x%3 == 0) {
            
            //if quantity is less than 0
            if (std::stoi((*++it)) < 0) {
                std::cerr << "Invalid inventory ID " << ((*--it)) 
                << " found in the inventory file." << std::endl;
            }

            //if it is an invalid code
            else if (((*--it))[0] != 'T') {
                std::cerr << "Invalid inventory ID " << ((*it)) 
                << " found in the inventory file." << std::endl;
            }

            //else get variables and pushback     
            else {
                int ID = std::stoi((*it).substr(1,4));
                int quant = std::stoi(*++it);
                std::string name = *++it;
                invList.push_back(Inventory(ID,quant,name));
                *it--;
                *it--;
            }
            
        }
    }
    //reset x
    x = 0;

    //set customers
    //loop through cusText
    for (it = cusText.begin(); it != cusText.end(); it++, x++) {

        //if its the first in the row
        if (x%6 == 0) {

            //get variables and pushback            
            int ID = std::stoi((*it).substr(1,4));
            std::string pre = (*it++).substr(0,1);
            std::string type = (*it++);
            int time = std::stoi(*it++);
            int quant = std::stoi(*it++);                
            int item = std::stoi((*it++).substr(1,4));
            std::string name = (*it);
            cusList.push_back(Customer(ID,pre,type,time,
            quant,item,name));
            *it--;
            *it--;
            *it--;
            *it--;
            *it--;
        }
    }

    //loop through customer list
    for (cusIt = cusList.begin(); cusIt != cusList.end(); cusIt++) {

        //if invalid ID
        if ((*cusIt).getPre() != "C") {
            std::cerr << "Invalid customer information found for ID " << (*cusIt).getPre() 
            << (*cusIt).getID() << " in the customer file." << std::endl;
        }

        bool IDCheck = false;

        //loop through inventory list
        for (invIt = invList.begin(); invIt != invList.end(); invIt++) {

            //If IDs are the same
            if ((*cusIt).getItem() == (*invIt).getID()) {

                IDCheck = true;

                //if renting
                if ((*cusIt).getType() == "rent" && (*cusIt).getPre() == "C") {

                    //if can rent
                    if ((*invIt).rentItem((*cusIt).getQuant()) == true) {
                        waitList.push_back(Waiting("renting",(*cusIt).getID(),
                        (*cusIt).getName(),(*cusIt).getQuant(), (*cusIt).getItem()));
                    }

                    //else pending
                    else {
                        waitList.push_back(Waiting("pending",(*cusIt).getID(),
                        (*cusIt).getName(),(*cusIt).getQuant(), (*cusIt).getItem()));
                    }
                }

                //if returning
                else if ((*cusIt).getType() == "return" && (*cusIt).getPre() == "C") {

                    //set counting
                    unsigned int itemCount = 0;

                    //goes through each thing in the wait list
                    for (waitIt = waitList.begin(); waitIt != waitList.end(); waitIt++) {

                        //if renting, has the item, and is the correct person, add to counter
                        if ((*waitIt).getType() == "renting" && (*waitIt).getItem() == (*cusIt).getItem() 
                        && (*waitIt).getID() == (*cusIt).getID()) {
                            itemCount++;
                        }
                    }

                    //if item found
                    if (itemCount > 0) {

                        //return item
                        (*invIt).returnItem((*cusIt).getQuant());

                        //find the item to be deleted
                        for (waitIt = waitList.begin(); waitIt != waitList.end(); waitIt++) {
                            if ((*waitIt).getType() == "renting" && (*waitIt).getItem() == (*cusIt).getItem() 
                            && (*waitIt).getID() == (*cusIt).getID()) {
                                waitList.erase(waitIt);
                                break;
                            }
                        }
                    }

                    //else error
                    else {
                        std::cerr << "Customer C" << std::setw(4) << std::setfill('0') 
                        << (*cusIt).getID() << " attempted to return item T" << std::setw(4) 
                        << std::setfill('0') << (*cusIt).getItem() << " which she/he did not rent." << std::endl;
                    }

                }
            }
        }
        if (IDCheck == false && (*cusIt).getType() == "rent") {
            std::cerr << "Customer C" << std::setw(4) << std::setfill('0') 
            << (*cusIt).getID() << " requested item T" << std::setw(4) << std::setfill('0') 
            << (*cusIt).getItem() << " which is not in the inventory." << std::endl;
        }
        else if (IDCheck == false && (*cusIt).getType() == "return") {
            std::cerr << "Customer C" << std::setw(4) << std::setfill('0') 
            << (*cusIt).getID() << " attempted to return item T" << std::setw(4) << std::setfill('0') 
            << (*cusIt).getItem() << " which is not in the inventory." << std::endl;
        }
    }

    //go through waiting list
    for (waitIt = waitList.begin(); waitIt != waitList.end(); waitIt++) {

        //go through inventory
        for (invIt = invList.begin(); invIt != invList.end(); invIt++) {

            //if prnding and correct item
            if ((*waitIt).getItem() == (*invIt).getID() && (*waitIt).getType() == "pending") {

                //if can rent is true
                if ((*invIt).rentItem((*waitIt).getQuant()) == true) {

                    //create temporary variables
                    std::string tempName = (*waitIt).getName();
                    int tempID = (*waitIt).getID();
                    int tempItem = (*waitIt).getItem();
                    int tempQuant = (*waitIt).getQuant();

                    //erase
                    waitList.erase(waitIt);

                    //new item to waiting list
                    waitList.push_back(Waiting("renting",tempID,tempName,tempQuant, tempItem));
                }
            }
        }
        
    }
  
    //sorting method
    //inventory
    //go through inventory list
    std::list<Inventory>::iterator invIt2;
    

    for (invIt = invList.begin(); invIt != invList.end(); ++invIt) {
        invIt2 = invIt;
        while (invIt2 != invList.end()) {
            if ((*invIt).getID() > (*invIt2).getID()) {
                Inventory temp = *invIt2;
                *invIt2 = *invIt;
                *invIt = temp;
            }
            ++invIt2;
        }
    }

    //Customers
    //new itterator
    std::list<Customer>::iterator cusIt2;
    
    //go through customer list
    for (cusIt = cusList.begin(); cusIt != cusList.end(); ++cusIt) {

        //set new iterator
        cusIt2 = cusIt;

        //go through new iterator
        while (cusIt2 != cusList.end()) {
            if ((*cusIt).getID() > (*cusIt2).getID()) {

                //swap data
                Customer temp = *cusIt2;
                *cusIt2 = *cusIt;
                *cusIt = temp;
            }
            ++cusIt2;
        }
    }

    //Waiting
    //new itterator
    std::list<Waiting>::iterator waitIt2;

    //go through wait list
    for (waitIt = waitList.begin(); waitIt != waitList.end(); ++waitIt) {

        //set new iterator
        waitIt2 = waitIt;

        //go through new iterator
        while (waitIt2 != waitList.end()) {
            if ((*waitIt).getItem() > (*waitIt2).getItem()) {

                //swap info
                Waiting temp = *waitIt2;
                *waitIt2 = *waitIt;
                *waitIt = temp;
            }
            ++waitIt2;
        }
    }
    //go through first iterator
    for (waitIt = waitList.begin(); waitIt != waitList.end(); ++waitIt) {

        //set new iterator
        waitIt2 = waitIt;

        //go through new iterator
        while (waitIt2 != waitList.end()) {
            if ((*waitIt).getID() > (*waitIt2).getID()) {

                //swap data
                Waiting temp = *waitIt2;
                *waitIt2 = *waitIt;
                *waitIt = temp;
            }
            ++waitIt2;
        }
    }

    //make customer unique
    //new list
    std::list<Customer> usedIDs;
    std::list<Customer>::iterator IDNumber;

    //go through cusList
    for (cusIt = cusList.begin(); cusIt !=cusList.end(); cusIt++) {
        
        //check if name is already in new list
        bool nameCheck = false;
        for (IDNumber = usedIDs.begin(); IDNumber != usedIDs.end();IDNumber++) {
            if ((*IDNumber).getID() == (*cusIt).getID()) {
                nameCheck = true;
            }
        }

        //if not, push_back
        if (nameCheck == false) {
            usedIDs.push_back(*cusIt);
        }
    }
    
    //set cusList to new list
    cusList = usedIDs;

    //printing
    //Invetory
    //loop through inventory list
    for (invIt = invList.begin(); invIt != invList.end(); invIt++) {
        
        //temp variables
        int pendingCount = 0;
        int rentingCount = 0;

        //inital print
        invOut << "T" << std::setw(4) << std::setfill('0') << (*invIt).getID();
        invOut << " " << (*invIt).getQuant() << " available " << (*invIt).getName() << std::endl;
        
        //go through wait list
        for (waitIt = waitList.begin(); waitIt != waitList.end(); waitIt++) {
            
            //if item ID is the same
            if ((*waitIt).getItem() == (*invIt).getID()) {
                
                //add to counts
                if ((*waitIt).getType() == "pending") {
                    pendingCount++;
                }
                else if ((*waitIt).getType() == "renting") {
                    rentingCount++;
                }
            }
        }

        //if there is a rent
        if (rentingCount > 0) {

            //initial print
            invOut << "Rental Customers:";

            //go through wait list
            for (waitIt = waitList.begin(); waitIt != waitList.end(); waitIt++) {

                //if renting and ID the same
                if ((*waitIt).getItem() == (*invIt).getID() && (*waitIt).getType() == "renting") {
                    invOut << " C" << std::setw(4) << std::setfill('0') << (*waitIt).getID();
                    invOut << " " << (*waitIt).getName() << " (" << (*waitIt).getQuant() << ")";
                }
            }
            invOut << " " << std::endl;
        }

        //if there is a pending
        if (pendingCount > 0) {

            //initial print
            invOut << "Pending Customers:";

            //go through wait list
            for (waitIt = waitList.begin(); waitIt != waitList.end(); waitIt++) {

                //if pending and ID the same
                if ((*waitIt).getItem() == (*invIt).getID() && (*waitIt).getType() == "pending") {
                    invOut << " C" << std::setw(4) << std::setfill('0') << (*waitIt).getID();
                    invOut << " " << (*waitIt).getName() << " (" << (*waitIt).getQuant() << ")";
                }
            }
            invOut << " " << std::endl;
        }
        invOut << std::endl;
    }   

    //Customer
    for (cusIt = cusList.begin(); cusIt !=cusList.end(); cusIt++) {
        
        //temp variables 
        int rentingCount = 0;
        int pendingCount = 0;

        //go through wait list
        for (waitIt = waitList.begin(); waitIt != waitList.end(); waitIt++) {

            //if if ID is the same
            if ((*cusIt).getID() == (*waitIt).getID()) {
                
                //add to counts
                if ((*waitIt).getType() == "renting") {
                    rentingCount++;
                }
                if ((*waitIt).getType() == "pending") {
                    pendingCount++;
                }
            }
        }

        //go through wait list
        for (waitIt = waitList.begin(); waitIt != waitList.end(); waitIt++) {

            //if the ID is the same
            if ((*cusIt).getID() == (*waitIt).getID()) {
                cusOut << "C" << std::setw(4) << std::setfill('0') 
                << (*cusIt).getID() << " " << (*cusIt).getName() << std::endl;
                break;
            }
        }

        //if there is a rent
        if (rentingCount > 0) {

            //initial print
            cusOut << "Rentals:";

            //go through wait list
            for (waitIt = waitList.begin(); waitIt != waitList.end(); waitIt++) {

                //if ID is the same
                if ((*waitIt).getID() == (*cusIt).getID() && (*waitIt).getType() == "renting") {
                    cusOut << " T" << std::setw(4) << std::setfill('0') 
                    << (*waitIt).getItem() << " (" << (*waitIt).getQuant() << ")";
                }
            }
            cusOut << " " << std::endl;
        }

        //if there is a pending
        if (pendingCount > 0) {

            //initial print
            cusOut << "Pending:";

            //go through waitList
            for (waitIt = waitList.begin(); waitIt != waitList.end(); waitIt++) {

                //if ID is the same
                if ((*waitIt).getID() == (*cusIt).getID() && (*waitIt).getType() == "pending") {
                    cusOut << " T" << std::setw(4) << std::setfill('0') 
                    << (*waitIt).getItem() << " (" << (*waitIt).getQuant() << ")";
                }
            }
            cusOut << " " << std::endl;
        }

        //final printing
        for (waitIt = waitList.begin(); waitIt !=waitList.end(); waitIt++) {
            if ((*cusIt).getID() == (*waitIt).getID()) {
                cusOut <<  std::endl;
                break;
            }
        }
    }
}



