#include<bits/stdc++.h>
using namespace std;

class MenuItems{
private:
    string code;
    string name;
    int price;

public:
    MenuItems(string code,string name,int p){
        this->code = code;
        this->name = name;
        price = p;
    }

    void setCode(const string &c) {
        code = c;
    }

    string getName() const {
        return name;
    }

    void setName(const string &n) {
        name = n;
    }

    int getPrice() const {
        return price;
    }

    void setPrice(int p) {
        price = p;
    }

};