#include<bits/stdc++.h>
#include<PaymentStrategy.h>
using namespace std;

class CreditCardPayment : public PaymentStrategy{
private:
    string cardNumber;
public:
    CreditCardPayment(string code){
        cardNumber = code;
    }
    void pay(double amount) override{
        //pay
    }
};