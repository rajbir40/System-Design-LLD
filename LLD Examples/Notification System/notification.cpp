#include <bits/stdc++.h>
#include <algorithm>
using namespace std;

// ------------------ Notification Interface ------------------
class INotification {
public:
    virtual string getContent() = 0;
    virtual ~INotification() {}
};

class SimpleNotification : public INotification {
private:
    string text;
public:
    SimpleNotification(string msg) : text(msg) {}
    string getContent() override {
        return text;
    }
};

// ------------------ Decorators ------------------
class INotificationDecorator : public INotification {
protected:
    INotification* notification;
public:
    INotificationDecorator(INotification* noti) : notification(noti) {}
};

class TimeStampDecorator : public INotificationDecorator {
public:
    TimeStampDecorator(INotification* n) : INotificationDecorator(n) {}
    string getContent() override {
        return "[2025-04-13 14:22:00] " + notification->getContent();
    }
};

class SignatureDecorator : public INotificationDecorator {
private:
    string signature;
public:
    SignatureDecorator(INotification* n, string sign)
        : INotificationDecorator(n), signature(sign) {}

    string getContent() override {
        return signature + notification->getContent();
    }
};

// ------------------ Observer Interfaces ------------------
class IObserver {
public:
    virtual void update() = 0;   // FIXED: pure virtual
    virtual ~IObserver() {}
};

class IObservable {
public:
    virtual void addObserver(IObserver* observer) = 0;
    virtual void removeObserver(IObserver* observer) = 0;
    virtual void notify() = 0;
    virtual ~IObservable() {}
};

// ------------------ Notification Strategy ------------------
class INotificationStrategy {
public:
    virtual void sendNotification(string text) = 0;
};

class EmailStrategy : public INotificationStrategy {
private:
    string emailId;
public:
    EmailStrategy(string mail) : emailId(mail) {}
    void sendNotification(string text) override {
        cout << "Notification sent to email: " << emailId << endl;
    }
};

class SMSStrategy : public INotificationStrategy {
private:
    string mobileNumber;
public:
    SMSStrategy(string no) : mobileNumber(no) {}
    void sendNotification(string text) override {
        cout << "Notification sent through SMS to: " << mobileNumber << endl;
    }
};

// ------------------ Observable Implementation ------------------
class NotificationObservable : public IObservable {
private:
    vector<IObserver*> observers;
    INotification* currentNotification = nullptr;
public:
    void addObserver(IObserver* o) override {
        auto it = find(observers.begin(), observers.end(), o);
        if (it == observers.end()) {
            observers.push_back(o);  // FIXED
        }
    }

    void removeObserver(IObserver* o) override {
        auto it = find(observers.begin(), observers.end(), o);
        if (it != observers.end()) {
            observers.erase(it);
        }
    }

    void notify() override {
        for (auto it : observers) {
            it->update();
        }
    }

    void setNotification(INotification* noti) {
        if (currentNotification != NULL) {
            delete currentNotification;
        }
        currentNotification = noti;
        notify();
    }

    string getNotification() {
        return currentNotification->getContent();
    }
};

// ------------------ Notification Service (Singleton) ------------------
class NotificationService {
private:
    NotificationObservable* observable;
    static NotificationService* notificationService;
    vector<INotification*> notifications;

    NotificationService() {          // FIXED: Constructor initializes observable
        observable = new NotificationObservable();
    }

public:
    static NotificationService* getInstance() {
        if (notificationService == nullptr) {
            notificationService = new NotificationService();
        }
        return notificationService;
    }

    NotificationObservable* getObservable() {
        return observable;
    }

    void sendNotification(INotification* notification) {
        notifications.push_back(notification);
        observable->setNotification(notification);
    }
};

NotificationService* NotificationService::notificationService = nullptr;

// ------------------ Observer Implementations ------------------
class Logger : public IObserver {
private:
    NotificationObservable* observable;
public:
    Logger(NotificationObservable* observable) : observable(observable) {
        observable->addObserver(this);
    }

    void update() override {
        cout << "New Notification Received: " << observable->getNotification() << endl;
    }
};

class NotificationEngine : public IObserver {
private:
    NotificationObservable* observable;
    vector<INotificationStrategy*> notificationStrategies;

public:
    NotificationEngine(NotificationObservable* o) : observable(o) {
        observable->addObserver(this);
    }

    void addNotificationStrategy(INotificationStrategy* strategy) {
        notificationStrategies.push_back(strategy);
    }

    void update() override {
        string notificationContent = observable->getNotification();
        for (auto it : notificationStrategies) {
            it->sendNotification(notificationContent);
        }
    }
};

// ------------------ Main ------------------
int main() {

    NotificationService* notificationService = NotificationService::getInstance();

    NotificationObservable* observable = notificationService->getObservable();

    Logger* logger = new Logger(observable);

    NotificationEngine* notificationEngine = new NotificationEngine(observable);

    notificationEngine->addNotificationStrategy(new EmailStrategy("rajbir7528@gmail.com"));
    notificationEngine->addNotificationStrategy(new SMSStrategy("7528949207"));

    INotification* notification = new SimpleNotification("Your order has arrived");
    notification = new TimeStampDecorator(notification);
    notification = new SignatureDecorator(notification, "Raj... ");

    notificationService->sendNotification(notification);

    return 0;
}
