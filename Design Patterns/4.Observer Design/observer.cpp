#include<bits/stdc++.h>
using namespace std;

class ISubscriber{
public:
    virtual void update(string video) = 0;
};

class IChannel{
public:
    virtual void subscribe(ISubscriber* s) = 0;
    virtual void unsubscribe(ISubscriber* s) = 0;
    virtual void notifySubscribrs(string video) = 0;
    virtual ~IChannel() {}
};

class Channel : public IChannel{
private:
    vector<ISubscriber*> subscribers;
    string name;
    string latestVideo;

public:
    Channel(string name){
        this->name = name;
    }

    void subscribe(ISubscriber* s) override {
        if(find(subscribers.begin(),subscribers.end(),s)==subscribers.end()){
            subscribers.push_back(s);
        }
    }

    void unsubscribe(ISubscriber* s) override {
        auto it = find(subscribers.begin(),subscribers.end(),s);
        if(it!=subscribers.end()){
            subscribers.erase(it);
        }
    }

    void notifySubscribrs(string video) override {
        for(auto it : subscribers){
            it->update(video);
        }
    }

    void uploadVideo(string video){
        this->latestVideo = video;
        cout<<"Video Uploaded : "+video<<endl;
        notifySubscribrs(video);
    }

    string getVideo(){
        return "Latest Video : "+latestVideo;
    }
};

class Subscriber : public ISubscriber{
private:
    string name;
    Channel* channel;

public:
    Subscriber(string name,Channel* channel){
        this->name = name;
        this->channel = channel;
    }

    void update(string video) override {
        cout<<"New Video uploade "+video<<endl;
    }
};

int main(){

    Channel* channel = new Channel("Mr. Beast");
    ISubscriber* s1 = new Subscriber("Rajbir",channel);
    Subscriber* s2 = new Subscriber("Tajbir",channel);

    channel->subscribe(s1);
    channel->subscribe(s2);

    channel->uploadVideo("Manali Vlog");


}