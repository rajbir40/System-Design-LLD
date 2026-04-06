#include<bits/stdc++.h>
#include <ctime>
using namespace std;

class BankAccount{
public:
    int accountNumber;
    double balance;

    BankAccount(int no){
        accountNumber = no;
        balance = 0;
    }
};


class Card{
public:
    int cardNumber;
    int linkedAccountNumber;
    int pin;

    Card(int no,int accNo,int pin){
        cardNumber = no;
        linkedAccountNumber = accNo;
        this->pin = pin;
    }
};

class BankingService{
public:
    map<int,Card*> cards;
    map<int,BankAccount*> bankAccounts;

    void addCard(Card* card){
        cards[card->cardNumber] = card;
    }

    void addBankAccount(BankAccount* account){
        bankAccounts[account->accountNumber] = account;
    }

    bool authenticate(Card* card,int pin){
        if(card->pin!=pin){
            return false;
        }
        int accountNo = card->linkedAccountNumber;
        if(bankAccounts.find(accountNo)!=bankAccounts.end()){
            return bankAccounts[accountNo]->accountNumber==card->linkedAccountNumber;
        }
        return false;
    }
    double getBalance(Card* card){
        int accountNo = card->linkedAccountNumber;
        return bankAccounts[accountNo]->balance;
    }
    void deposit(Card* card,double amount){
        int accountNo = card->linkedAccountNumber;
        bankAccounts[accountNo]->balance+=amount;
        cout<<amount<<" "<<"Deposited"<<endl;
    }
    void withdraw(Card* card,double amount){
        int accountNo = card->linkedAccountNumber;
        if(bankAccounts[accountNo]->balance<amount){
            cout<<"Insufficient Amount"<<endl;
            return;
        }
        bankAccounts[accountNo]->balance-=amount;
    }
};

class BankServiceProxy{
public:
    BankingService* bankService;

    BankServiceProxy(BankingService* service){
        bankService = service;
    }

    bool authenticate(Card* card,int pin){
        return bankService->authenticate(card,pin);
    }
    double getBalance(Card* card){
        return bankService->getBalance(card);
    }
    void deposit(Card* card,double amount){
        bankService->deposit(card,amount);
    }
    void withdraw(Card* card,double amount){
        bankService->withdraw(card,amount);
    }
};

class AuthenticationStrategy{
public:
    virtual bool authenticate(Card* card,int pin,BankServiceProxy* proxy) = 0;
};

class AuthenticateByPin : public AuthenticationStrategy{
public:
    bool authenticate(Card* card,int pin,BankServiceProxy* proxy){
        return proxy->authenticate(card,pin);
    }
};

enum class TransactionStatus{
    PENDING,
    COMPLETED,
    CANCELLED
};

enum class TransactionType{
    DEPOSIT,
    WITHDRAW,
    INQUIRY
};

class Transaction{
public:
    static int idCounter;
    int transactionId;
    double amount;
    time_t timestamp;
    TransactionStatus status;
    TransactionType type;

    Transaction(double amount,TransactionType type){
        this->transactionId = idCounter++;
        this->amount = amount;
        this->type = type;
        this->status = TransactionStatus::PENDING;
        this->timestamp = time(nullptr);
    }

    virtual void execute(BankServiceProxy* ,Card*,double) = 0;
};
int Transaction::idCounter=0;

class WithdrawTransaction : public Transaction{
public:
    WithdrawTransaction(double amount,TransactionType = TransactionType::WITHDRAW)
        : Transaction(amount,TransactionType::WITHDRAW) {}

    void execute(BankServiceProxy* proxy,Card* card,double amount) override {
        proxy->withdraw(card,amount);
    }
};

class DepositTransaction : public Transaction{
public:
    DepositTransaction(double amount)
        : Transaction(amount,TransactionType::DEPOSIT) {}

    void execute(BankServiceProxy* proxy,Card* card,double amount) override {
        proxy->deposit(card,amount);
    }
};

class InquiryTransaction : public Transaction{
public:
    InquiryTransaction()
        : Transaction(0.0,TransactionType::INQUIRY) {}

    void execute(BankServiceProxy* proxy,Card* card,double amount) override {
        proxy->getBalance(card);
    }
};

class CashDispenser{
public:
    void dispense(int amount){
        cout<<"Dispense amount : "<<amount<<endl;
    }
};

class ATM{
public:
    BankServiceProxy* bankService;
    CashDispenser* cashDispenser;
    AuthenticateByPin* authentication;
    bool isAuthenticated;
    Card* currentCard;
    int currentPin;

    ATM(BankingService* service){
        bankService = new BankServiceProxy(service);
        cashDispenser = new CashDispenser();
        authentication = new AuthenticateByPin();
        isAuthenticated = false;
        currentCard = NULL;
        currentPin = 0;
    }

    void startSession(Card* card){
        int pin;
        cout<<"Please Insert Your Card :"<<endl;
        cout<<"Enter the Pin :";
        cin>>pin;
        authenticate(card,pin);
    }

    void authenticate(Card* card,int pin){
        if(bankService->authenticate(card,pin)){
            currentCard = card;
            currentPin = pin;
            isAuthenticated = true;
        }
        else{
            cout<<"Incorrect Pin"<<endl;
        }
    }

    void performTransaction(Transaction* transaction){
        if(!isAuthenticated){
            cout<<"Please authenticate"<<endl;
            return;
        }
        transaction->execute(bankService,currentCard,transaction->amount);
    }

};

int main(){

    BankingService* bankService = new BankingService();
    ATM* atm = new ATM(bankService);
    

    BankAccount* account = new BankAccount(1234);

    Card* card = new Card(1,account->accountNumber,3997);

    bankService->addBankAccount(account);
    bankService->addCard(card);

    atm->startSession(card);

    Transaction* transaction = new DepositTransaction(200.0);

    atm->performTransaction(transaction);

    cout<<"Balance: "<<account->balance<<endl;

}