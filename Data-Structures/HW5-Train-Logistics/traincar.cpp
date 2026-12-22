#include <vector>
#include <algorithm>
#include "traincar.h"

// Detach the first car, preserving both lists' links.
static TrainCar* PopFront(TrainCar*& train) {
    if (!train) return NULL;
    TrainCar* car = train;
    train = car->next;
    if (train) train->prev = NULL;
    car->next = car->prev = NULL;
    return car;
}

void DeleteAllCars(TrainCar*& train) {
    while (train) delete PopFront(train);
}

void PushBack(TrainCar*& train, TrainCar* const& car) {
    if (!car) return;
    car->next = NULL;
    car->prev = NULL;
    if (!train) { train = car; return; }
    TrainCar* last = train;
    while (last->next) last = last->next;
    last->next = car;
    car->prev = last;
}

void TotalWeightAndCountCars(TrainCar*& train, int& weight, int& engines,
    int& freight, int& passenger, int& dining, int& sleeping) {
    weight = engines = freight = passenger = dining = sleeping = 0;
    for (TrainCar* car = train; car; car = car->next) {
        weight += car->getWeight();
        engines += car->isEngine();
        freight += car->isFreightCar();
        passenger += car->isPassengerCar();
        dining += car->isDiningCar();
        sleeping += car->isSleepingCar();
    }
}

static double Speed(int engines, int weight) {
    return weight > 0 ? 3000.0 * engines * 550 * 3600 / (20.0 * 2 * 5280 * weight) : 0;
}

float CalculateSpeed(TrainCar*& train) {
    int w,e,f,p,d,s;
    TotalWeightAndCountCars(train,w,e,f,p,d,s);
    return Speed(e,w);
}

// Search in one direction; engines and freight block dining access.
static int Distance(TrainCar* car, bool forward, bool dining) {
    int distance = 0;
    while (car) {
        if (dining ? car->isDiningCar() : car->isEngine()) return distance;
        if (dining && (car->isEngine() || car->isFreightCar())) return -1;
        car = forward ? car->next : car->prev;
        ++distance;
    }
    return -1;
}

static int Nearest(int left, int right) {
    if (left < 0) return right;
    if (right < 0) return left;
    return std::min(left,right);
}

float AverageDistanceToDiningCar(TrainCar*& train) {
    int count = 0, total = 0;
    for (TrainCar* car = train; car; car = car->next) {
        if (!car->isPassengerCar()) continue;
        int distance = Nearest(Distance(car,false,true),Distance(car,true,true));
        if (distance < 0) return -1;
        total += distance;
        ++count;
    }
    return count ? float(total)/count : 0;
}

int ClosestEngineToSleeperCar(TrainCar*& train) {
    int closest = -1;
    for (TrainCar* car = train; car; car = car->next) {
        if (car->isSleepingCar())
            closest = Nearest(closest,Nearest(Distance(car,false,false),Distance(car,true,false)));
    }
    return closest;
}

// Greedily choose the engine count that ships the longest feasible
// prefix of freight, preferring fewer engines on ties.
std::vector<TrainCar*> ShipFreight(TrainCar*& engine, TrainCar*& freight,
                                  int minSpeed, int maxCar) {
    std::vector<TrainCar*> trains;
    while (engine && freight && maxCar > 1) {
        int bestEngines = 0, bestFreight = 0, engineCount = 0, engineWeight = 0;
        for (TrainCar* e = engine; e && engineCount < maxCar-1; e = e->next) {
            ++engineCount;
            engineWeight += e->getWeight();
            int weight = engineWeight, count = 0;
            for (TrainCar* f = freight; f && count + engineCount < maxCar; f = f->next) {
                weight += f->getWeight();
                if (Speed(engineCount,weight) < minSpeed) break;
                ++count;
            }
            if (count > bestFreight) { bestFreight = count; bestEngines = engineCount; }
        }
        if (!bestFreight) break;
        TrainCar* train = NULL;
        for (int i=0; i<bestEngines; ++i) PushBack(train,PopFront(engine));
        for (int i=0; i<bestFreight; ++i) PushBack(train,PopFront(freight));
        trains.push_back(train);
    }
    return trains;
}

// Preserve relative order within each resulting train and distribute
// non-engine weight in proportion to the number of assigned engines.
void Separate(TrainCar*& t1, TrainCar*& t2, TrainCar*& t3) {
    t2 = t3 = NULL;
    int engines = 0, otherWeight = 0;
    for (TrainCar* car=t1; car; car=car->next) {
        if (car->isEngine()) ++engines;
        else otherWeight += car->getWeight();
    }
    int leftEngines = engines/2;
    double target = engines ? double(otherWeight)*leftEngines/engines : otherWeight/2.0;
    int leftWeight = 0;
    bool rightStarted = false;
    while (t1) {
        TrainCar* car = PopFront(t1);
        if (car->isEngine()) {
            if (leftEngines > 0) { PushBack(t2,car); --leftEngines; }
            else PushBack(t3,car);
        } else if (!rightStarted && leftWeight + car->getWeight()/2.0 <= target) {
            leftWeight += car->getWeight();
            PushBack(t2,car);
        } else {
            rightStarted = true;
            PushBack(t3,car);
        }
    }
}
