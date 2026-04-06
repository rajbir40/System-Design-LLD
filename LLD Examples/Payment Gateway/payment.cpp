#include <bits/stdc++.h>
using namespace std;

struct PaymentRequest {
    string sender;
    string receiver;
    int amount;
    string currency;

    PaymentRequest(string s,string r,int a,string c){
        sender = s;
        receiver = r;
        amount = a;
        currency = c;
    }
};

class BankingSystem {
public:
    virtual bool processPayment(double amount) = 0;
    virtual ~BankingSystem() {}
};

class PaytmBankingSystem : public BankingSystem {
public:
    bool processPayment(double amount) override {
        int r = rand() % 100;
        return r < 80;
    }
};

class RazorpayBankingSystem : public BankingSystem {
public:
    bool processPayment(double amount) override {
        cout << "[BankingSystem-Razorpay] Processing payment of " << amount << "...\n";
        int r = rand() % 100;
        return r < 90;
    }
};


// ======================== TEMPLATE METHOD =============================

class PaymentGateway {
protected:
    BankingSystem* bankingSystem;
public:
    PaymentGateway() : bankingSystem(nullptr) {}
    
    virtual ~PaymentGateway() {}   // IMPORTANT: virtual destructor

    virtual bool processPayment(PaymentRequest* request){
        if (!validate(request)) {
            cout << "[PaymentGateway] Validation failed for " << request->sender << ".\n";
            return false;
        }
        if (!initiate(request)) {
            cout << "[PaymentGateway] Initiation failed for " << request->sender << ".\n";
            return false;
        }
        if (!confirm(request)) {
            cout << "[PaymentGateway] Confirmation failed for " << request->sender << ".\n";
            return false;
        }
        return true;
    }

    virtual bool validate(PaymentRequest* request) = 0;
    virtual bool initiate(PaymentRequest* request) = 0;
    virtual bool confirm(PaymentRequest* request) = 0;
};


// ======================== PAYTM GATEWAY ===============================

class PaytmGateway : public PaymentGateway {
public:
    PaytmGateway() {
        bankingSystem = new PaytmBankingSystem();
    }

    ~PaytmGateway() {
        delete bankingSystem;
    }

    bool validate(PaymentRequest* request) override {
        cout << "[Paytm] Validating payment for " << request->sender << ".\n";
        return (request->amount > 0 && request->currency == "INR");
    }

    bool initiate(PaymentRequest* request) override {
        cout << "[Paytm] Initiating payment of " << request->amount << " " << request->currency
             << " for " << request->sender << ".\n";
        return bankingSystem->processPayment(request->amount);
    }

    bool confirm(PaymentRequest* request) override {
        cout << "[Paytm] Confirming payment for " << request->sender << ".\n";
        return true;
    }
};


// ======================== RAZORPAY GATEWAY ===============================

class RazorpayGateway : public PaymentGateway {
public:
    RazorpayGateway() {
        bankingSystem = new RazorpayBankingSystem();
    }

    ~RazorpayGateway() {
        delete bankingSystem;
    }

    bool validate(PaymentRequest* request) override {
        cout << "[Razorpay] Validating payment for " << request->sender << ".\n";
        return request->amount > 0;
    }

    bool initiate(PaymentRequest* request) override {
        cout << "[Razorpay] Initiating payment of " << request->amount << " " << request->currency
             << " for " << request->sender << ".\n";
        return bankingSystem->processPayment(request->amount);
    }

    bool confirm(PaymentRequest* request) override {
        cout << "[Razorpay] Confirming payment for " << request->sender << ".\n";
        return true;
    }
};


// ======================== PROXY PATTERN ===============================

class PaymentGatewayProxy : public PaymentGateway {
private:
    PaymentGateway* realPaymentGateway;
    int retries;

public:
    PaymentGatewayProxy(PaymentGateway* p, int n) : realPaymentGateway(p), retries(n) {}

    ~PaymentGatewayProxy() {
        delete realPaymentGateway;   // IMPORTANT
    }

    bool processPayment(PaymentRequest* request) override {
        bool result = false;

        for (int attempt = 0; attempt < retries; attempt++) {
            if (attempt > 0) {
                cout << "[Proxy] Retrying payment (attempt " << (attempt+1)
                     << ") for " << request->sender << ".\n";
            }
            result = realPaymentGateway->processPayment(request);
            if (result) break;
        }

        if (!result) {
            cout << "[Proxy] Payment failed after " << retries 
                 << " attempts for " << request->sender << ".\n";
        }
        return result;
    }

    bool validate(PaymentRequest* request) override {
        return realPaymentGateway->validate(request);
    }

    bool initiate(PaymentRequest* request) override {
        return realPaymentGateway->initiate(request);
    }

    bool confirm(PaymentRequest* request) override {
        return realPaymentGateway->confirm(request);
    }
};


// ======================== FACTORY ===============================

enum class GatewayType {
    PAYTM,
    RAZORPAY
};

class PaymentGatewayFactory {
public:
    PaymentGateway* createGateway(GatewayType type) {
        if (type == GatewayType::PAYTM) {
            return new PaymentGatewayProxy(new PaytmGateway(), 2);
        }
        return new PaymentGatewayProxy(new RazorpayGateway(), 2);
    }
};


// ======================== SERVICE ===============================

class PaymentService {
private:
    PaymentGateway* gateway = nullptr;   // initialize pointer
public:

    ~PaymentService() {
        delete gateway;   // clean up memory
    }

    void setGateway(PaymentGateway* pg) {
        if (gateway) delete gateway;
        gateway = pg;
    }

    bool processPayment(PaymentRequest* request) {
        if (!gateway) {
            cout << "[PaymentService] No gateway selected.\n";
            return false;
        }
        return gateway->processPayment(request);
    }
};


// ======================== CONTROLLER ===============================

class PaymentController {
public:
    bool processPayment(PaymentRequest* request, GatewayType type) {
        PaymentGatewayFactory factory;
        PaymentService service;

        PaymentGateway* gateway = factory.createGateway(type);
        service.setGateway(gateway);

        return service.processPayment(request);
    }
};


// ========================= MAIN (TEST) ============================

int main() {
    srand(time(NULL));

    PaymentController controller;

    PaymentRequest req("Alice", "Bob", 500, "INR");

    cout << "\n--- Using Paytm ---\n";
    controller.processPayment(&req, GatewayType::PAYTM);

    cout << "\n--- Using Razorpay ---\n";
    controller.processPayment(&req, GatewayType::RAZORPAY);

    return 0;
}
