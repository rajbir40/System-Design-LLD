#include<bits/stdc++.h>
#include<Restaurent.h>
#include<MenuItems.h>
using namespace std;

class Cart {
private:
    Restaurent* restaurant;
    vector<MenuItems> items;

public:
    Cart() {
        restaurant = nullptr;
    }

    void addItem(const MenuItems& item) {
        if (!restaurant) {
            cerr << "Cart: Set a restaurant before adding items." << endl;
            return;
        }
        items.push_back(item);
    }

    double getTotalCost() const {
        double sum = 0;
        for (const auto& it : items) {
            sum += it.getPrice();
        }
        return sum;
    }

    bool isEmpty() {
        return (!restaurant || items.empty());
    }

    void clear() {
        items.clear();
        restaurant = nullptr;
    }

    // Getters and Setters
    void setRestaurant(Restaurent* r) {
        restaurant = r;
    }

    Restaurent* getRestaurant() const {
        return restaurant;
    }

    const vector<MenuItems>& getItems() const {
        return items;
    }
};
