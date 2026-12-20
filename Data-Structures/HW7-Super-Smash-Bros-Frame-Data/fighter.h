#ifndef __fighter_h_
#define __fighter_h_

class Fighter {
    public:
        //INITIAL
        Fighter();

        //ACCESSORS
        int getJab() const {
            return jab;
        }
        int getSTilt() const {
            return sTilt;
        }
        int getUTilt() const {
            return uTilt;
        }
        int getDTilt() const {
            return dTilt;
        }
        int getSSmash() const {
            return sSmash;
        }
        int getUSmash() const {
            return uSmash;
        }
        int getDSmash() const {
            return dSmash;
        }

        //MODIFIERS
        void setJab(int aJab) {
            jab = aJab;
        }
        void setSTilt(int aSTilt) {
            sTilt = aSTilt;
        }
        void setUTilt(int aUTilt) {
            uTilt = aUTilt;
        }
        void setDTilt(int aDTilt) {
            dTilt = aDTilt;
        }
        void setSSmash(int aSSmash) {
            sSmash = aSSmash;
        }
        void setUSmash(int aUSmash) {
            uSmash = aUSmash;
        }
        void setDSmash(int aDSmash) {
            dSmash = aDSmash;
        }
    
    private:
        int jab;
        int sTilt;
        int uTilt;
        int dTilt;
        int sSmash;
        int uSmash;
        int dSmash;

};
#endif