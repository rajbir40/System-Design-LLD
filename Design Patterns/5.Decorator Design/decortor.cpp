#include <bits/stdc++.h>
using namespace std;

class BasePizza {
public:
    virtual void make() = 0;
    virtual int cost() = 0;
    virtual ~BasePizza(){}
};

// ---------------- Concrete Pizzas -----------------

class Margarita : public BasePizza {
public:
    void make() override {
        cout << "Margarita Pizza";
    }

    int cost() override {
        return 150;
    }
};

class CheezySeven : public BasePizza {
public:
    void make() override {
        cout << "Cheezy Seven Pizza";
    }

    int cost() override {
        return 250;
    }
};

// ---------------- Decorator Base Class -----------------

class ToppingDecorator : public BasePizza {
protected:
    BasePizza* pizza;
public:
    ToppingDecorator(BasePizza* p) { pizza = p; }
    virtual ~ToppingDecorator() {}
};

// ---------------- Concrete Decorators -----------------

class ExtraCheese : public ToppingDecorator {
public:
    ExtraCheese(BasePizza* p) : ToppingDecorator(p) {}

    void make() override {
        pizza->make();
        cout << " + Extra Cheese";
    }

    int cost() override {
        return pizza->cost() + 40;
    }
};

class ExtraMushroom : public ToppingDecorator {
public:
    ExtraMushroom(BasePizza* p) : ToppingDecorator(p) {}

    void make() override {
        pizza->make();
        cout << " + Extra Mushroom";
    }

    int cost() override {
        return pizza->cost() + 30;
    }
};

// ---------------- Main -----------------

int main() {

    BasePizza* pizza = new Margarita();
    pizza = new ExtraCheese(pizza);
    pizza = new ExtraMushroom(pizza);

    cout << "Order: ";
    pizza->make();
    cout << endl;

    cout << "Total Cost = ₹" << pizza->cost() << endl;

    return 0;
}
