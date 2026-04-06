#include <iostream>
using namespace std;

class Database{
public:
    virtual void save(string data) = 0;
};

class MySQLDatabase : public Database{  // Low-level module
public:
    void save(string data) override {
        cout << "Executing SQL Query: INSERT INTO users VALUES('" << data << "');" << endl;
    }
};

class MongoDBDatabase : public Database{  // Low-level module
public:
    void save(string data) override {
        cout << "Executing MongoDB Function: db.users.insert({name: '" << data << "'})" << endl;
    }
};

class UserService {  
private:
    Database* db;

public:
    UserService(Database* database){
        this->db = database;
    }

    void store(string data) {
        db->save(data);  
    }
};

int main() {

    MySQLDatabase mysql;
    MongoDBDatabase mongodb;
    
    UserService service1(&mysql);
    service1.store("Rajbir");
    
}