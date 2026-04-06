#include<bits/stdc++.h>
#include <string>
using namespace std;

class Message{
public:
    static int idCounter;
    int messageId;
    string content;
    
    Message(string content){
        this->messageId = idCounter++;
        this->content = content;
    }
};
int Message::idCounter=0;

class ISubscriber{
public:
    virtual void consume(Message* message) = 0;
};

class Subscriber : public ISubscriber{
public:
    string name;

    void consume(Message* message) override{
        cout<<message->content<<endl;
    }
};

class Topic{
public:
    string title;
    map<ISubscriber*,int> subscribers;

    Topic(string title){
        this->title = title;
    }

    void addSubscriber(ISubscriber * subscriber){
        subscribers[subscriber]++;
    }

    void removeSubscriber(ISubscriber * subscriber){
        subscribers.erase(subscriber);
    }

    void publishMessage(Message* message){
        for(auto it : subscribers){
            it.first->consume(message);
        }
    }
};

class Broker{
public:
    map<string,Topic*> topics;

    Broker(){
        topics = {};
    }

    void createTopic(string title){
        topics[title] = new Topic(title);
    }

    void publishMessage(Message* message,string title){
        if(topics.count(title)){
            topics[title]->publishMessage(message);
        }
    }

    void subscribe(string topicName, Subscriber* sub) {
        if (topics.count(topicName)) {
            topics[topicName]->addSubscriber(sub);
        }
    }
};

class Publisher {
    Broker* broker;

public:
    Publisher(Broker* broker) : broker(broker) {}

    void publishMessage(Message* msg, string topic) {
        broker->publishMessage(msg, topic);
    }
};

int main() {
    Broker broker;
    broker.createTopic("news");
    broker.createTopic("sports");

    Subscriber alice, bob;
    alice.name = "Alice";
    bob.name = "Bob";

    broker.subscribe("news", &alice);
    broker.subscribe("news", &bob);
    broker.subscribe("sports", &alice);

    Publisher pub(&broker);

    Message headline("Breaking: system design is fun");
    pub.publishMessage(&headline, "news");

    Message score("Final: 3-2");
    pub.publishMessage(&score, "sports");

    Message ghost("No one subscribed");
    pub.publishMessage(&ghost, "weather");

    return 0;
}