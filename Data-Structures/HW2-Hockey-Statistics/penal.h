#ifndef __penal_h_
#define __penal_h_

#include <string>

class NamePenal {
    public:
        NamePenal();
        NamePenal(std::string aName, int aLength, int aPenal, float aPerc);

        //ACCESSORS
        std::string getName() const;
        int getLength();
        int getPenal() const;

        //MODIFIERS
        void setName(std::string n);
        void addPenal();
        float setPerc();

    private:
        std::string name;
        int length;
        int penal;
        float perc;

};

bool PenalSort(const NamePenal& n1, const NamePenal& n2);

#endif