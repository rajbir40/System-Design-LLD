#include <bits/stdc++.h>
using namespace std;

class vendingMachine;
class noCoinState;
class hasCoinState;
class dispenseState;
class soldOutState;

class Item {
public:
  int itemId;
  string name;
  int price;
  int quantity;

  Item(int id,string name, int price, int quantity) {
    this->itemId = id;
    this->name = name;
    this->price = price;
    this->quantity = quantity;
  }

  string getName() { return name; }
  int getItemId() { return itemId; }
  int getPrice() { return price; }
  int getQuantity() { return quantity; }
  Item *getItem() { return this; }
  void setQuantity(int quantity) { this->quantity = quantity; }
  void setPrice(int price) { this->price = price; }
  void setName(string name) { this->name = name; }
};

enum class Coin { ONE, TWO, FIVE, TEN };

class InventoryManager {
public:
  map<int, int> itemStock;
  map<int, Item *> idToItem;

  InventoryManager() {
    itemStock = {};
    idToItem = {};
  }

  void additem(Item* item, int quantity) {
    idToItem[item->getItemId()] = item;
    itemStock[item->getItemId()]+=quantity;
  }
  void removeitem(int itemId) {
    itemStock[itemId]--;
    if (itemStock[itemId] == 0) {
      itemStock.erase(itemId);
      idToItem.erase(itemId);
    }
  }
  int getitemStock(int itemId) {
    return itemStock[itemId];
  }
  Item* getitem(int itemId) { return idToItem[itemId]; }
};

class vendingMachineState {
public:
  virtual vendingMachineState *insertCoin(vendingMachine *machine,int coin) = 0;
  virtual vendingMachineState *selectItem(vendingMachine *machine,int itemId) = 0;
  virtual vendingMachineState *dispense(vendingMachine *machine) = 0;
  virtual vendingMachineState *refund(vendingMachine *machine) = 0;
  //virtual vendingMachineState *reset(vendingMachine *machine) = 0;
  virtual ~vendingMachineState(){}
};

class vendingMachine {
public:
  InventoryManager *inventory;
  int balance;
  int selectedItemId;

  vendingMachineState* currentState;
  vendingMachineState* noCoinState;
  vendingMachineState *hasCoinState;
  vendingMachineState *dispenseState;
  vendingMachineState *soldOutState;

  vendingMachine();

  vendingMachineState *getNoCoinState() { return noCoinState; }

  vendingMachineState *gethasCoinState() { return hasCoinState; }

  vendingMachineState *getdispenseState() { return dispenseState; }

  vendingMachineState *getsoldOutState() { return soldOutState; }

  void insertCoin(int coin){
    currentState = currentState->insertCoin(this,coin);
  }

  void selectItem(int itemId){
    currentState = currentState->selectItem(this,itemId);
  }

  void dispense(){
    currentState = currentState->dispense(this);
  }

  void refund(){
    currentState = currentState->refund(this);
  }

  void addBalance(int bal){
    balance+=bal;
  }

  void reset(){
    balance = 0;
    selectedItemId = -1;
    currentState = noCoinState;
  }

  bool checkAvailability(int itemId){
    return inventory->getitemStock(itemId)>0;
  }

  Item* getItem(int itemId){
    return inventory->getitem(itemId);
  }

};

class noCoinState : public vendingMachineState {
public:
  vendingMachineState *insertCoin(vendingMachine *machine, int coin) override {
    machine->addBalance(coin);
    return machine->gethasCoinState();
  }

  vendingMachineState *selectItem(vendingMachine *machine,int itemId) override {
    return machine->getNoCoinState();
  }

  vendingMachineState *dispense(vendingMachine *machine) override {
    return machine->getNoCoinState();
  }

  vendingMachineState *refund(vendingMachine *machine) override {
    return machine->getNoCoinState();
  }
};

class hasCoinState : public vendingMachineState {
public:
  vendingMachineState *insertCoin(vendingMachine *machine, int coin) override {
    machine->addBalance(coin);
    return machine->gethasCoinState();
  }

  vendingMachineState *selectItem(vendingMachine *machine,int itemId) override {
    if(!machine->checkAvailability(itemId)){
      return machine->gethasCoinState();
    }
    machine->selectedItemId = itemId;
    return machine->getdispenseState();
  }

  vendingMachineState *dispense(vendingMachine *machine) override {
    return machine->gethasCoinState();
  }

  vendingMachineState *refund(vendingMachine *machine) override {
    machine->reset();
    return machine->getNoCoinState();
  }
};

class dispenseState : public vendingMachineState {
public:
  vendingMachineState *insertCoin(vendingMachine *machine, int coin) override {
    return machine->getdispenseState();
  }

  vendingMachineState *selectItem(vendingMachine *machine,int itemId) override {
    return machine->getdispenseState();
  }

  vendingMachineState *dispense(vendingMachine *machine) override {
    Item* item = machine->getItem(machine->selectedItemId);
    if(!item){
      return machine->getsoldOutState();
    }
    if(machine->balance<item->price){
      return machine->gethasCoinState();
    }
    machine->inventory->removeitem(machine->selectedItemId);
    machine->balance-=item->price;
    return machine->getNoCoinState();
  }

  vendingMachineState *refund(vendingMachine *machine) override {
    return machine->getdispenseState();
  }
};

class soldOutState : public vendingMachineState {
public:
  vendingMachineState *insertCoin(vendingMachine *machine, int coin) override {
    return machine->getsoldOutState();
  }

  vendingMachineState *selectItem(vendingMachine *machine,int itemId) override {
    return machine->getsoldOutState();
  }

  vendingMachineState *dispense(vendingMachine *machine) override {
    return machine->getsoldOutState();
  }

  vendingMachineState *refund(vendingMachine *machine) override {
    if (machine->balance>0) {
      machine->balance = 0;
      machine->reset();
    }
    return machine->getNoCoinState();
  }
};

vendingMachine::vendingMachine(){
  inventory = new InventoryManager();
  balance = 0;
  selectedItemId = -1;
  noCoinState = new class noCoinState();
  hasCoinState = new class hasCoinState();
  dispenseState = new class dispenseState();
  soldOutState = new class soldOutState();
  currentState = noCoinState;
}

int main() {
  vendingMachine vm;

  Item *chips = new Item(1, "Chips", 10, 5);
  Item *cola = new Item(2, "Cola", 12, 3);

  vm.inventory->additem(chips, chips->getQuantity());
  vm.inventory->additem(cola, cola->getQuantity());

  cout << "Initial chips stock: " << vm.inventory->getitemStock(1) << '\n';
  cout << "Initial cola stock: " << vm.inventory->getitemStock(2) << '\n';

  // Flow 1: buy chips exactly.
  vm.insertCoin(5);
  vm.insertCoin(5);
  vm.selectItem(1);
  vm.dispense();
  cout << "Balance after chips purchase: " << vm.balance << '\n';
  cout << "Chips stock after purchase: " << vm.inventory->getitemStock(1) << '\n';

  // Flow 2: insufficient amount for cola.
  vm.insertCoin(10);
  vm.selectItem(2);
  vm.dispense();
  cout << "Balance after failed cola dispense: " << vm.balance << '\n';

  // Refund remaining money.
  vm.refund();
  cout << "Balance after refund: " << vm.balance << '\n';

  return 0;
}