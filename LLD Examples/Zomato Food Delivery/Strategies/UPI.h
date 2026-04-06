#include<bits/stdc++.h>
#include<PaymentStrategy.h>
using namespace std;

class UPIPayment : public PaymentStrategy{
private:
    string cardNumber;
public:
    UPIPayment(string code){
        cardNumber = code;
    }
    void pay(double amount) override{
        //pay
    }
};