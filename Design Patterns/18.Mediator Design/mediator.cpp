#include<bits/stdc++.h>
using namespace std;

class Colleague;

class IMediator {
public:
    virtual ~IMediator() {}
    virtual void registerColleague(Colleague* c) = 0;
    virtual void send(string from, string msg) = 0;
    virtual void sendPrivate(string from, string to,string msg) = 0;
};

class Colleague {
protected:
    IMediator* mediator;  

public:
    Colleague(IMediator* m) {
        mediator = m;
        mediator->registerColleague(this);
    }
    virtual ~Colleague() {}

    virtual string getName() = 0;
    virtual void send(string msg) = 0;
    virtual void sendPrivate(string to,string msg) = 0;
    virtual void receive(string from,string msg) = 0;
};

class ChatMediator : public IMediator{
public:
    vector<Colleague*> colleaues;
    vector<pair<string,string>> muted;
public:
    void registerColleague(Colleague* c) override {
        colleaues.push_back(c);
    }
    void mute(string who,string whom){
        muted.push_back({who,whom});
    }
    void send(string from,string message) override {
        for(auto receiver : colleaues){
            if(receiver->getName()==from){
                continue;
            }
            bool isMuted = false;
            for(auto it : muted){
                if(it.second==from && it.first==receiver->getName()){
                    isMuted = true;
                    break;
                }
            }
            if(!isMuted){
                receiver->receive(from,message);
            }
        }
    }
    void sendPrivate(string from,string to,string message) override {
        for(auto receiver : colleaues){
            if(receiver->getName()==to){
                bool isMuted = false;
                for(auto it : muted){
                    if(it.second==from && it.first==to){
                        isMuted = true;
                        break;
                    }
                }
                if(!isMuted){
                    receiver->receive(from,message);
                }
            }
        }
    }
};

class User : public Colleague {
private:
    string name;

public:
    User(const string& n, IMediator* m)
      : Colleague(m) {
        name = n;
    }

    string getName() override {
        return name;
    }

    void send(string msg) override {
        mediator->send(name, msg);
    }

    void sendPrivate(string to, string msg) override {
        mediator->sendPrivate(name, to, msg);
    }

    void receive(string from, string msg) override {
        cout << "    " << name << " got from " << from << ": " << msg << "\n";
    }
};

int main() {
    ChatMediator* chatRoom = new ChatMediator();

    User* user1 = new User("Rohan", chatRoom);
    User* user2 = new User("Neha",  chatRoom);
    User* user3 = new User("Mohan", chatRoom);

    // Rohan mutes Mohan
    chatRoom->mute("Rohan", "Mohan");

    // broadcast from Rohan
    user1->send("Hello Everyone!");

    // private from Mohan to Neha
    user3->sendPrivate("Neha", "Hey Neha!");

    // cleanup
    delete user1;
    delete user2;
    delete user3;
    delete chatRoom;
    return 0;
}