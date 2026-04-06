#include<bits/stdc++.h>
using namespace std;

class Product{
private:
    string name;
    string category;
    double price;
public:
    Product(string s,string c,double p){
        name = s;
        category = c;
        price = p;
    }
    string getname(){
        return name;
    }
    string getcategory(){
        return category;
    }
    double getprice(){
        return price;
    }
};

class CartItem{
private:
    Product* p;
    int quantity;
public:
    CartItem(Product* p,int qty){
        this->p = p;
        this->quantity = qty;
    }
    double gettotal(){
        return p->getprice()*quantity;
    }
    int getQuantity(){
        return quantity;
    }
    Product* getproduct(){
        return p;
    }
};

class Cart{
private:
    vector<CartItem*> items;
    bool loyalityMember;
    double originalTotal;
    double currentTotal;
    string paymentBank;
public:
    Cart(){
        loyalityMember = false;
        originalTotal = 0.0;
        currentTotal = 0.0;
        paymentBank = "";
    }
    void addProduct(Product* product,int qty){
        CartItem* item = new CartItem(product,qty);
        items.push_back(item);
        originalTotal+=item->gettotal();
        currentTotal+=item->gettotal();
    }
    double getOriginalTotal(){
        return originalTotal;
    }
    double getCurrentTotal(){
        return currentTotal;
    }
    void setLoyalityMember(bool member){
        loyalityMember = member;
    }
    void applyDiscount(double discount){
        currentTotal-=discount;
        if(currentTotal<0){
            currentTotal = 0;
        }
    }
    bool isLoyalityMember(){
        return loyalityMember;
    }
    void setPaymentsBank(string bank){
        paymentBank = bank;
    }
    string getPaymentBank(){
        return paymentBank;
    }
    vector<CartItem*> getCartItems(){
        return items;
    }
};

class IDiscountStrategy{
public:
    virtual double calculate(double baseamount) = 0;
};

class FlatDiscountStrategy : public IDiscountStrategy{
private:
    double amount;
public:
    FlatDiscountStrategy(double amt){
        amount = amt;
    }
    double calculate(double baseAmount) override {
        return min(baseAmount,amount);
    }
};

class PercentageDiscountStrategy : public IDiscountStrategy{
private:
    double percentage;
public:
    PercentageDiscountStrategy(int percent){
        percentage = percent;
    }
    double calculate(double base) override {
        return (percentage/100.0)*base;
    }
};

class PercentageWithCapStrategy : public IDiscountStrategy {
private:
    double percent;
    double cap;
public:
    PercentageWithCapStrategy(double pct, double capVal) {
        percent = pct;
        cap = capVal;
    }
    double calculate(double baseAmount) override {
        double disc = (percent / 100.0) * baseAmount;
        if (disc > cap) {
            return cap;
        }
        return disc;
    }
};

enum StrategyType {
    FLAT,
    PERCENT,
    PERCENT_WITH_CAP
};

class DiscountStrategyManager{
private:
    static DiscountStrategyManager* instance;
public:
    static DiscountStrategyManager* getInstance(){
        if(instance==nullptr){
            instance = new DiscountStrategyManager();
        }
        return instance;
    }
    IDiscountStrategy* getStrategy(StrategyType type, double param1, double param2 = 0.0) const {
        if (type == StrategyType::FLAT) {
            return new FlatDiscountStrategy(param1);
        }
        if (type == StrategyType::PERCENT) {
            return new PercentageDiscountStrategy(param1);
        }
        if (type == StrategyType::PERCENT_WITH_CAP) {
            return new PercentageWithCapStrategy(param1, param2);
        }
        return nullptr;
    }
};

DiscountStrategyManager* DiscountStrategyManager::instance=nullptr;

class Coupon{
private:
    Coupon* nextCoupon;
public:
    Coupon(){
        nextCoupon = nullptr;
    }
    void setNext(Coupon* c){
        nextCoupon = c;
    }
    Coupon* getNext(){
        return nextCoupon;
    }
    void applyDiscount(Cart* cart){
        if(isApplicable(cart)){
            double discount = getDiscount(cart);
            cart->applyDiscount(discount);
            cout<<name()<<" "<<"applied: "<<discount<<endl;
            if(!isCombinable()){
                return;
            }
        }
        if(nextCoupon){
            nextCoupon->applyDiscount(cart);
        }
    }
    virtual bool isApplicable(Cart* cart) = 0;
    virtual double getDiscount(Cart* cart) = 0;
    virtual bool isCombinable() {
        return true;
    }
    virtual string name() = 0;
};

class SeasonalOffer : public Coupon{
private:
    double percentage;
    string category;
    IDiscountStrategy* strategy;
public:
    SeasonalOffer(double percent,string catg){
        percentage = percent;
        category = catg;
        strategy = DiscountStrategyManager::getInstance()->getStrategy(StrategyType::PERCENT,percent);
    }
    bool isApplicable(Cart* cart) override {
        for(auto item : cart->getCartItems()){
            if(item->getproduct()->getcategory()==category){
                return true;
            }
        }
        return false;
    }
    double getDiscount(Cart* cart) override {
        double subTotal = 0.0;
        for(auto item : cart->getCartItems()){
            if(item->getproduct()->getcategory()==category){
                subTotal+=item->getproduct()->getprice();
            }
        }
        return strategy->calculate(subTotal);
    }
    bool isCombinable() override {
        return true;
    }
    string name() override {
        return "Seasonal Offer " + to_string((int)percentage) + " % off " + category;
    }
};

class LoyaltyDiscount : public Coupon {
private:
    double percent;
    IDiscountStrategy* strat;
public:
    LoyaltyDiscount(double pct) {
        percent = pct;
        strat = DiscountStrategyManager::getInstance()->getStrategy(StrategyType::PERCENT, percent);
    }
    bool isApplicable(Cart* cart) override {
        return cart->isLoyalityMember();
    }
    double getDiscount(Cart* cart) override {
        return strat->calculate(cart->getCurrentTotal());
    }
    string name() override {
        return "Loyalty Discount " + to_string((int)percent) + "% off";
    }
};

class CouponManager{
private:
    static CouponManager* instance;
    Coupon* head;
    CouponManager(){
        head = nullptr;
    }
public:
    static CouponManager* getInstance(){
        if(instance==nullptr){
            instance = new CouponManager();
        }
        return instance;
    }
    void registerCoupon(Coupon* coupon) {
        if (!head) {
            head = coupon;
        } else {
            Coupon* cur = head;
            while (cur->getNext()) {
                cur = cur->getNext();
            }
            cur->setNext(coupon);
        }
    }
    vector<string> getApplicableCoupons(Cart* cart){
        vector<string> res;
        Coupon* curr = head;
        while(curr){
            if(curr->isApplicable(cart)){
                res.push_back(curr->name());
            }
            curr = curr->getNext();
        }
        return res;
    }
    double applyAll(Cart* cart) {
        if (head) {
            head->applyDiscount(cart);
        }
        return cart->getCurrentTotal();
    }
};

CouponManager* CouponManager::instance=nullptr;

int main() {

    CouponManager* mgr = CouponManager::getInstance();
    mgr->registerCoupon(new SeasonalOffer(10, "Clothing"));
    mgr->registerCoupon(new LoyaltyDiscount(5));

    Product* p1 = new Product("Winter Jacket", "Clothing", 1000);
    Product* p2 = new Product("Smartphone", "Electronics", 20000);
    Product* p3 = new Product("Jeans", "Clothing", 1000);
    Product* p4 = new Product("Headphones", "Electronics", 2000);

    Cart* cart = new Cart();
    cart->addProduct(p1, 1);
    cart->addProduct(p2, 1);
    cart->addProduct(p3, 2);
    cart->addProduct(p4, 1);
    cart->setLoyalityMember(true);
    cart->setPaymentsBank("ABC");

    cout << "Original Cart Total: " << cart->getOriginalTotal() << " Rs" << endl;



    vector<string> applicable = mgr->getApplicableCoupons(cart);
    cout << "Applicable Coupons:" << endl;
    for (string name : applicable) {
        cout << " - " << name << endl;
    }

    double finalTotal = mgr->applyAll(cart);
    cout << "Final Cart Total after discounts: " << finalTotal << " Rs" << endl;


    return 0;
}