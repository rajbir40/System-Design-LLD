#include <bits/stdc++.h>
using namespace std;

/* ------------------------------------------------------
                PRODUCT & FACTORY
------------------------------------------------------ */
class Product {
private:
    int sku;
    string name;
    double price;
public:
    Product(int sku, string name, double price) :
        sku(sku), name(name), price(price) {}

    int getsku() { return sku; }
    double getprice() { return price; }
    string getname() { return name; }
};

class ProductFactory {
public:
    static Product* createProduct(int sku) {
        if (sku == 101) return new Product(101, "Apple", 20);
        if (sku == 102) return new Product(102, "Banana", 10);
        return new Product(sku, "Item" + to_string(sku), 100);
    }
};

/* ------------------------------------------------------
                INVENTORY STORE INTERFACE
------------------------------------------------------ */
class InventoryStore {
public:
    virtual ~InventoryStore() {}
    virtual void addProduct(Product* prod, int qty) = 0;
    virtual void removeProduct(int sku, int qty) = 0;
    virtual int checkStock(int sku) = 0;
    virtual vector<Product*> listAvailableProducts() = 0;
};

/* ------------------------------------------------------
                DB INVENTORY STORE
------------------------------------------------------ */
class dbInventoryStore : public InventoryStore {
private:
    map<int,int> stocks;
    map<int,Product*> products;
public:
    void addProduct(Product* p, int qty) override {
        int sku = p->getsku();
        stocks[sku] += qty;
        if (!products.count(sku)) {
            products[sku] = p;
        }
    }

    void removeProduct(int sku, int qty) override {
        if (!stocks.count(sku)) return;
        stocks[sku] -= qty;
        if (stocks[sku] <= 0) {
            stocks.erase(sku);
            products.erase(sku);
        }
    }

    int checkStock(int sku) override {
        return stocks.count(sku) ? stocks[sku] : 0;
    }

    vector<Product*> listAvailableProducts() override {
        vector<Product*> v;
        for (auto &p : stocks)
            if (p.second > 0) v.push_back(products[p.first]);
        return v;
    }
};

/* ------------------------------------------------------
                INVENTORY MANAGER
------------------------------------------------------ */
class InventoryManager {
private:
    InventoryStore* store;
public:
    InventoryManager(InventoryStore* s) : store(s) {}

    void addStock(int sku, int qty) {
        Product* p = ProductFactory::createProduct(sku);
        store->addProduct(p, qty);
    }

    void removeStock(int sku, int qty) {
        store->removeProduct(sku, qty);
    }

    int checkStock(int sku) {
        return store->checkStock(sku);
    }

    vector<Product*> getAvailableProducts() {
        return store->listAvailableProducts();
    }
};

/* ------------------------------------------------------
                REPLENISH STRATEGY
------------------------------------------------------ */
class ReplenishStrategy {
public:
    virtual void replenish(InventoryManager* manager, map<int,int> items) = 0;
    virtual ~ReplenishStrategy() {}
};

class ThresholdReplenishStrategy : public ReplenishStrategy {
private:
    int threshold;
public:
    ThresholdReplenishStrategy(int t) : threshold(t) {}

    void replenish(InventoryManager* manager, map<int,int> items) override {
        cout << "[ThresholdReplenish] Checking threshold...\n";
        for (auto &it : items) {
            int sku = it.first, qty = it.second;
            int current = manager->checkStock(sku);
            if (current < threshold) {
                manager->addStock(sku, qty);
                cout << "  Added " << qty << " to SKU " << sku << "\n";
            }
        }
    }
};

class WeeklyReplenishStrategy : public ReplenishStrategy {
public:
    void replenish(InventoryManager* manager, map<int,int> items) override {
        cout << "[WeeklyReplenish] Weekly check triggered.\n";
    }
};

/* ------------------------------------------------------
                DARK STORE
------------------------------------------------------ */
class DarkStore {
private:
    string name;
    double x, y;
    InventoryManager* manager = nullptr;
    ReplenishStrategy* strategy = nullptr;

public:
    DarkStore(string n, double X, double Y) : name(n), x(X), y(Y) {}

    void setInventoryManager(InventoryManager* m) {
        manager = m;
    }

    void setReplenishStrategy(ReplenishStrategy* s) {
        strategy = s;
    }

    double distanceTo(double ux, double uy) {
        return sqrt((x-ux)*(x-ux) + (y-uy)*(y-uy));
    }

    void runReplenishment(map<int,int> items) {
        if (strategy) strategy->replenish(manager, items);
    }

    vector<Product*> getAllProducts() {
        return manager->getAvailableProducts();
    }

    string getName() { return name; }
};

/* ------------------------------------------------------
            DARK STORE MANAGER (SINGLETON)
------------------------------------------------------ */
class DarkStoreManager {
private:
    DarkStoreManager() {}
    vector<DarkStore*> stores;
    static DarkStoreManager* instance;
public:
    static DarkStoreManager* getInstance() {
        if (!instance) instance = new DarkStoreManager();
        return instance;
    }

    void addDarkStore(DarkStore* ds) {
        stores.push_back(ds);
    }

    vector<DarkStore*> getNearestStore(double ux, double uy, int maxDist) {
        vector<pair<double,DarkStore*>> v;
        for (auto ds : stores) {
            double d = ds->distanceTo(ux, uy);
            if (d <= maxDist) v.push_back({d, ds});
        }
        sort(v.begin(), v.end());
        vector<DarkStore*> ans;
        for (auto &p : v) ans.push_back(p.second);
        return ans;
    }
};
DarkStoreManager* DarkStoreManager::instance = nullptr;

/* ------------------------------------------------------
                        CART
------------------------------------------------------ */
class Cart {
private:
    vector<pair<Product*,int>> items;
public:
    void addItem(Product* p, int qty) {
        items.push_back({p,qty});
    }

    double getTotal() {
        double cost = 0;
        for (auto &it : items) cost += it.first->getprice() * it.second;
        return cost;
    }

    vector<pair<Product*,int>> getItems() {
        return items;
    }
};

/* ------------------------------------------------------
                        USER
------------------------------------------------------ */
class User {
public:
    string name;
    double x, y;
    Cart* cart;

    User(string n, double X, double Y) : name(n), x(X), y(Y) {
        cart = new Cart();
    }

    Cart* getCart() { return cart; }
};

/* ------------------------------------------------------
                        ORDER
------------------------------------------------------ */
class Order {
public:
    static int nextId;
    int id;
    User* user;
    vector<pair<Product*,int>> items;
    double total;

    Order(User* u) : user(u) {
        id = nextId++;
        total = 0;
    }
};
int Order::nextId = 1;

/* ------------------------------------------------------
                ORDER MANAGER (SINGLETON)
------------------------------------------------------ */
class OrderManager {
private:
    OrderManager() {}
    static OrderManager* instance;
    vector<Order*> orders;

public:
    static OrderManager* getInstance() {
        if (!instance) instance = new OrderManager();
        return instance;
    }

    void placeOrder(User* user, Cart* cart) {
        Order* o = new Order(user);
        o->items = cart->getItems();
        o->total = cart->getTotal();
        orders.push_back(o);

        cout << "\nOrder Placed! ID = " << o->id 
             << " | Total = " << o->total << "\n";
    }
};
OrderManager* OrderManager::instance = nullptr;

/* ------------------------------------------------------
                        MAIN (DEMO)
------------------------------------------------------ */
int main() {
    // Create inventory
    dbInventoryStore* inv = new dbInventoryStore();
    InventoryManager* im = new InventoryManager(inv);

    // Add some stock
    im->addStock(101, 10);
    im->addStock(102, 5);

    // Create a dark store
    DarkStore* store = new DarkStore("Store A", 10, 10);
    store->setInventoryManager(im);

    // Replenish
    store->setReplenishStrategy(new ThresholdReplenishStrategy(10));
    store->runReplenishment({{101, 5}, {102, 10}});

    // User & order
    User* u = new User("Raj", 10, 10);
    u->getCart()->addItem(ProductFactory::createProduct(101), 2);

    // Place order
    OrderManager::getInstance()->placeOrder(u, u->getCart());

    return 0;
}
