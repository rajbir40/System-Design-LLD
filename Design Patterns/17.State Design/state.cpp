#include<bits/stdc++.h>
using namespace std;

class VendingMachine;

class NoCoinState;
class HasCoinState;
class DispenseState;
class SoldOutState;

class VendingState{
public: 
    virtual VendingState* insertCoin(VendingMachine* machine,int coin) = 0;
    virtual VendingState* selectItem(VendingMachine* machine) = 0;
    virtual VendingState* dispense(VendingMachine* machine) = 0;
    virtual VendingState* returnCoin(VendingMachine* machine) = 0;
    virtual VendingState* refill(VendingMachine* machine,int quantity) = 0;
    virtual string getStateName() = 0;
};

class VendingMachine{
public:
    VendingState* currentState;
    int itemCount;
    int itemPrice;
    int insertedCoins;

    VendingState* noCoinState;
    VendingState* hasCoinState;
    VendingState* dispenseState;
    VendingState* soldOutState;

public:

    VendingMachine(int itemCount,int itemPrice);

    void insertCoin(int coins);
    void selectItem();
    void dispense();
    void returnCoin();
    void refill(int qty);
    void printStatus();

    VendingState* getNoCoinState() { 
        return noCoinState;
    }
    VendingState* getHasCoinState() { 
        return hasCoinState;
    }
    VendingState* getDispenseState() { 
        return dispenseState; 
    }
    VendingState* getSoldOutState() { 
        return soldOutState;
    }

    int getItemCount(){
        return itemCount;
    }
    int getItemPrice(){
        return itemPrice;
    }
    void setItemPrice(int price){
        itemPrice = price;
    }
    void incrimentItemCount(int count){
        itemCount+=count;
    }
    void decrementItemCount(){
        itemCount--;
    }
    void addCoin(int coin){
        insertedCoins+=coin;
    }
    int getInsertedCoin(){
        return insertedCoins;
    }
    void setInsertedCoin(int coin){
        insertedCoins = coin;
    }

};

class NoCoinState : public VendingState{
public:
    VendingState* insertCoin(VendingMachine* machine, int coin) override {
        machine->setInsertedCoin(coin);
        return machine->getHasCoinState();
    }
    
    VendingState* selectItem(VendingMachine* machine) override {
        return machine->getNoCoinState();
    }
    
    VendingState* dispense(VendingMachine* machine) override {
        return machine->getNoCoinState();
    }
    
    VendingState* returnCoin(VendingMachine* machine) override {
        return machine->getNoCoinState();
    }

    VendingState* refill(VendingMachine* machine, int quantity) override {
        machine->incrimentItemCount(quantity);
        return machine->getNoCoinState();
    }
    
   string getStateName() override {
        return "NO_COIN";
    }
};

class HasCoinState : public VendingState{
public:
    VendingState* insertCoin(VendingMachine* machine, int coin) override {
        machine->addCoin(coin);
        return machine->getHasCoinState();
    }
    
    VendingState* selectItem(VendingMachine* machine) override {
        if(machine->getInsertedCoin() < machine->getItemPrice()){
            cout << "Not enough coins inserted!\n";
            return machine->getHasCoinState();
        }
        return machine->getDispenseState();
    }

    
    VendingState* dispense(VendingMachine* machine) override {
        return machine->getHasCoinState();
    }
    
    VendingState* returnCoin(VendingMachine* machine) override {
        machine->setInsertedCoin(0);
        return machine->getHasCoinState();
    }

    VendingState* refill(VendingMachine* machine, int quantity) override {
        return machine->getHasCoinState();
    }
    
   string getStateName() override {
        return "HAS_COIN";
    }
};

class DispenseState : public VendingState{
public:
    VendingState* insertCoin(VendingMachine* machine, int coin) override {
        return machine->getHasCoinState();
    }
    
    VendingState* selectItem(VendingMachine* machine) override {
        return machine->getDispenseState();
    }
    
    VendingState* dispense(VendingMachine* machine) override {
        machine->decrementItemCount();
        machine->setInsertedCoin(0);

        if(machine->getItemCount() == 0)
            return machine->getSoldOutState();

        return machine->getNoCoinState();
    }

    
    VendingState* returnCoin(VendingMachine* machine) override {
        machine->setInsertedCoin(0);
        return machine->getHasCoinState();
    }

    VendingState* refill(VendingMachine* machine, int quantity) override {
        return machine->getHasCoinState();
    }
    
   string getStateName() override {
        return "DISPENSING";
    }
};

class SoldOutState : public VendingState{
public:
    VendingState* insertCoin(VendingMachine* machine, int coin) override {
        return machine->getSoldOutState();
    }
    
    VendingState* selectItem(VendingMachine* machine) override {
        return machine->getSoldOutState();
    }
    
    VendingState* dispense(VendingMachine* machine) override {
        return machine->getSoldOutState();
    }
    
    VendingState* returnCoin(VendingMachine* machine) override {
        return machine->getSoldOutState();
    }

    VendingState* refill(VendingMachine* machine, int quantity) override {
        machine->incrimentItemCount(quantity);
        return machine->getNoCoinState();
    }
    
   string getStateName() override {
        return "SOLD_OUT";
    }
};

VendingMachine::VendingMachine(int itemCount, int itemPrice) {

    this->itemCount = itemCount;
    this->itemPrice = itemPrice;
    this->insertedCoins = 0; 
    
    // Create state objects
    noCoinState = new NoCoinState();
    hasCoinState = new HasCoinState();
    dispenseState = new DispenseState();
    soldOutState = new SoldOutState();
    
    // Set initial state
    if (itemCount  > 0) {
        currentState = noCoinState;
    } else {
        currentState = soldOutState;
    }
}

void VendingMachine::insertCoin(int coins){
    currentState = currentState->insertCoin(this,coins);
}
void VendingMachine::selectItem(){
    currentState = currentState->selectItem(this);
}
void VendingMachine::dispense(){
    currentState = currentState->dispense(this);
}
void VendingMachine::returnCoin(){
    currentState = currentState->returnCoin(this);
}
void VendingMachine::refill(int qty){
    currentState = currentState->refill(this,qty);
}
void VendingMachine::printStatus(){
    cout << "\n--- Vending Machine Status ---" << endl;
    cout << "Items remaining: " << itemCount << endl;
    cout << "Inserted coin: Rs " << insertedCoins << endl;
    cout << "Current state: " << currentState->getStateName() << endl << endl;
}

int main() {
    VendingMachine vm(2, 10);

    vm.printStatus();

    vm.insertCoin(5);
    vm.selectItem();
    vm.printStatus();

    vm.insertCoin(10);
    vm.selectItem();
    vm.dispense();
    vm.printStatus();

    vm.insertCoin(10);
    vm.selectItem();
    vm.dispense();
    vm.printStatus();

    vm.refill(3);
    vm.printStatus();
}