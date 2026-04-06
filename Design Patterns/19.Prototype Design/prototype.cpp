#include<bits/stdc++.h>
using namespace std;

class Cloneable{
public:
    virtual Cloneable* clone() = 0;
    virtual ~Cloneable(){}
};

class NPC : public Cloneable{
public:
    string name;
    int health;
    int attack;
    int defense;
    
    NPC(string s,int h,int a,int d){
        name = s;
        health = h;
        attack = a;
        defense = d;
    }

    NPC(NPC& other){
        name = other.name;
        health = other.health;
        attack = other.attack;
        defense = other.defense;
    }

    Cloneable* clone(){
        return new NPC(*this);
    }

    void describe() {
        cout << "NPC " << name  << " [HP=" << health  << " ATK=" << attack 
             << " DEF=" << defense << "]\n";
    }

    void setName(string n) {
        name = n;
    }
    void setHealth(int h) { 
        health = h;
    }
    void setAttack(int a) {
         attack = a; 
    }
    void setDefense(int d){
        defense = d;
    }
};

int main(){

    NPC* alien = new NPC("Jadoo",10,20,30);

    NPC* alien1 = dynamic_cast<NPC*>(alien->clone());
    alien1->describe();

    delete alien;
    delete alien1;



}