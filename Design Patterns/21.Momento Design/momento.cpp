#include<bits/stdc++.h>
using namespace std;

class Momento{
private:
    map<string,string> momento;
public:
    Momento(map<string,string> mp){
        momento = mp;
    }
    map<string,string> getMomento(){
        return momento;
    }
};

class Database{
private:
    map<string,string> records;
public:
    void insert(string key,string value){
        records[key] = value;
    }
    void update(string key,string value){
        records[key] = value;
    }
    void remove(string key){
        records.erase(key);
    }
    Momento* createMomento(){
        return new Momento(records);
    }
    void restore(Momento* m){
        records = m->getMomento();
    }
    void displayRecords() {
        cout << "\n--- Current Database State ---" << endl;
        if (records.empty()) {
            cout << "Database is empty" << endl;
        } else {
            for (const auto& record : records) {
                cout << record.first << " = " << record.second << endl;
            }
        }
        cout << "-----------------------------\n" << endl;
    }

};

class TransactionManager {
private:
    Momento* backup;
    
public:
    TransactionManager() : backup(nullptr) {}
    
    ~TransactionManager(){
        if(backup){
            delete backup;
        }
    }
    
    void beginTransaction(Database& db){
        if(backup){
            delete backup;
            backup = nullptr;
        }
        backup = db.createMomento();
    }

    void commit(){
        if(backup){
            delete backup;
            backup = nullptr;
        }
    }

    void rollback(Database& db){
        if(backup){
            db.restore(backup);
        }
    }


   
};


int main() {
    Database db;
    TransactionManager txManager;
   
    //success scenario
    txManager.beginTransaction(db);
    db.insert("user1", "Aditya");
    db.insert("user2", "Rohit");
    txManager.commit(); 


    // Failed scenario
    txManager.beginTransaction(db);
    db.insert("user3", "Saurav");
    db.insert("user4", "Manish");

    db.displayRecords();
    
    // Some error -> Rollback
    cout << "ERROR: Something went wrong during transaction!" << endl;
    txManager.rollback(db);
    
    db.displayRecords();
    
    return 0;
}