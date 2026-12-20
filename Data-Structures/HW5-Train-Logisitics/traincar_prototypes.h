// =======================================================================
//
// IMPORTANT NOTE: You should edit this file
//                 This file is #include'd from traincar.h and main.cpp
//
// =======================================================================
//
// There are a number of additional functions used in main.cpp that
// you need to declare and implement.  Study main.cpp and the provided
// output to determine the arguments, return type, and overall
// behavior.
//
// Add all required additional function prototypes here
// (you may also add your own helper function prototypes here too)
//
// Implement these functions in "traincar.cpp"
//

//Delete Cars
void DeleteAllCars(TrainCar* &train);

//Add Car
void PushBack(TrainCar* &train, TrainCar* const &car);

//Calculate Weight And Count Cars
void TotalWeightAndCountCars(TrainCar* &train,int &total_weight,int &num_engines,
int &num_freight_cars,int &num_passenger_cars,int &num_dining_cars,int &num_sleeping_cars);

//Calculate Speed
float CalculateSpeed(TrainCar* &train);

//Get Average Distance To Dining Car
float AverageDistanceToDiningCar(TrainCar* &train);

//Get Closest Engine To Sleeper Car
int ClosestEngineToSleeperCar(TrainCar* &train);

//ShipFreight Problem
std::vector<TrainCar*> ShipFreight(TrainCar* &engine, TrainCar* &freight, int minSpeed, int maxCar);

//Seperate
void Separate(TrainCar* &t1,TrainCar* &t2,TrainCar* &t3);
