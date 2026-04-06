#include<bits/stdc++.h>
using namespace std;

enum class VehicleType{
    BIKE,
    CAR,
    TRUCK
};

class Vehicle{
private:
    int id;
    string name;
    VehicleType type;

public:
    Vehicle(int id,string name,VehicleType type){
        this->id = id;
        this->name = name;
        this->type = type;
    }
    VehicleType getVehicleType(){
        return type;
    }
    string getVehicleName(){
        return name;
    }
};

class ParkingSpot{
public:
    virtual bool canFitVehicle(Vehicle* vehicle) = 0;
    virtual bool checkAvailability() = 0;
    virtual void setAvailability(bool b) = 0;
};

class CarSpot : public ParkingSpot {
public:
    int id;
    bool isAvailable;
    VehicleType vehicleSupported;

public:
    CarSpot(int id,VehicleType vehicleSupported){
        this->id = id;
        this->vehicleSupported = vehicleSupported;
        isAvailable = true;
    }
    bool canFitVehicle(Vehicle* vehicle) override {
        return vehicleSupported==vehicle->getVehicleType();
    }
    bool checkAvailability() override {
        return isAvailable;
    }
    void setAvailability(bool b) override {
        isAvailable = b;
    }
};

class BikeSpot : public ParkingSpot {
public:
    int id;
    bool isAvailable;
    VehicleType vehicleSupported;
public:
    BikeSpot(int id,VehicleType vehicleSupported){
        this->id = id;
        this->vehicleSupported = vehicleSupported;
        isAvailable = true;
    }
    bool canFitVehicle(Vehicle* vehicle) override {
        return vehicleSupported==vehicle->getVehicleType();
    }
    bool checkAvailability() override {
        return isAvailable;
    }
    void setAvailability(bool b) override {
        isAvailable = b;
    }
};

class TruckSpot : public ParkingSpot {
public:
    int id;
    bool isAvailable;
    VehicleType vehicleSupported;
public:
    TruckSpot(int id,VehicleType vehicleSupported){
        this->id = id;
        this->vehicleSupported = vehicleSupported;
        isAvailable = true;
    }
    bool canFitVehicle(Vehicle* vehicle) override {
        return vehicleSupported==vehicle->getVehicleType();
    }
    bool checkAvailability() override {
        return isAvailable;
    }
    void setAvailability(bool b) override {
        isAvailable = b;
    }
};

class Ticket{
public:
    int id;
    ParkingSpot* parkingSpot;
    Vehicle* vehicle;

public:
    Ticket(int id,ParkingSpot* spot,Vehicle* vehicle){
        cout<<"hello"<<endl;
        this->id = id;
        this->parkingSpot = spot;
        this->vehicle = vehicle;
    }
    ParkingSpot* getParkingSpot(){
        return parkingSpot;
    }
};

class Floor{
public:
    int level;
    vector<ParkingSpot*> parkingSpots;
public: 
    Floor(int level){
        this->level = level;
    }
    void addParkingSpot(ParkingSpot* spot){
        parkingSpots.push_back(spot);
    }
    bool isAvailableSpot(Vehicle* vehicle){
        for(auto spot : parkingSpots){
            if(spot->checkAvailability() && spot->canFitVehicle(vehicle)){
                return true;
            }
        }
        return false;
    }
    ParkingSpot* getParkingSpot(Vehicle* vehicle){
        for(auto spot : parkingSpots){
            if(spot->checkAvailability() && spot->canFitVehicle(vehicle)){
                return spot;
            }
        }
        return NULL;
    }
    Ticket* parkVehicle(Vehicle* vehicle){
        if(isAvailableSpot(vehicle)){
            ParkingSpot* spot = getParkingSpot(vehicle);
            spot->setAvailability(false);
            Ticket* ticket = new Ticket(1,spot,vehicle);
            return ticket;
        }
        return NULL;
    }
};

class ParkingLot{
public:
    vector<Floor*> floors;

public:
    void addFloor(Floor* floor){
        floors.push_back(floor);
    }
    bool isFloorAvailable(Vehicle* vehicle){
        for(auto floor : floors){
            if(floor->isAvailableSpot(vehicle)){
                return true;
            }
        }
        return false;
    }
    Ticket* assignParking(Vehicle* vehicle){
        if(isFloorAvailable(vehicle)){
            for(auto floor : floors){
                if(floor->isAvailableSpot(vehicle)){
                    Ticket* ticket = floor->parkVehicle(vehicle);
                    return ticket;
                }
            }
        }
        return NULL;
    }
    void clearParking(Ticket* ticket){
        ticket->getParkingSpot()->setAvailability(true);
    }
};

class EntryGate{
public:
    int id;
    ParkingLot* parkingLot;

public:
    EntryGate(int id,ParkingLot* lot){
        this->id = id;
        parkingLot = lot;
    }
    Ticket* generateTicket(Vehicle* vehicle){
        Ticket* ticket = parkingLot->assignParking(vehicle);
        cout<<"Ticket generated for "+vehicle->getVehicleName()<<endl;
        return ticket;
    }
};

class ExitGate{
public:
    int id;
    ParkingLot* parkingLot;

public:
    ExitGate(int id,ParkingLot* lot){
        this->id = id;
        parkingLot = lot;
    }
    void processTicket(Ticket* ticket){
        parkingLot->clearParking(ticket);
    }
};

int main(){

    ParkingLot* parkingLot = new ParkingLot();
    
    Floor* floor = new Floor(0);
    ParkingSpot* bikeSpot = new BikeSpot(1,VehicleType::BIKE);
    ParkingSpot* carSpot = new CarSpot(2,VehicleType::CAR);
    
    floor->addParkingSpot(bikeSpot);
    floor->addParkingSpot(carSpot);

    parkingLot->addFloor(floor);

    EntryGate* entry = new EntryGate(1,parkingLot);
    ExitGate* exit = new ExitGate(1,parkingLot);

    Vehicle* car = new Vehicle(1,"Verna",VehicleType::CAR);
    Vehicle* bike = new Vehicle(2,"Bullet",VehicleType::BIKE);

    Ticket* ticket = entry->generateTicket(car);


    cout<<ticket->getParkingSpot()->checkAvailability()<<endl;

    exit->processTicket(ticket);

    cout<<ticket->getParkingSpot()->checkAvailability()<<endl;
    

}