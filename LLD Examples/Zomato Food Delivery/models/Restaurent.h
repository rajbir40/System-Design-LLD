#include<bits/stdc++.h>
#include<MenuItems.h>
using namespace std;

class Restaurent{
private:
    static int nextRestaurentId;
    int restaurentId;
    string name;
    string address;
    vector<MenuItems*> foodItems;

public:
    Restaurent(string name,string address){
        this->name = name;
        this->address = address;
        nextRestaurentId++;
        this->restaurentId = nextRestaurentId;
    }

    void addItem(MenuItems* item){
        foodItems.push_back(item);
    }
};