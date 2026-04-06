#include<bits/stdc++.h>
using namespace std;

class ICommand{
public:
    virtual void execute() = 0;
    virtual void undo() = 0;
};

class Fan{
public:
    void on(){
        cout<<"Fan turned ON"<<endl;
    }
    void off(){
        cout<<"Fan turned OFF"<<endl;
    }
};

class Light{
public:
    void on(){
        cout<<"Light turned ON"<<endl;
    }
    void off(){
        cout<<"Light turned OFF"<<endl;
    }
};

class LightCommand : public ICommand{
private:
    Light* light;
public:
    LightCommand(Light* l){
        light = l;
    }
    
    void execute() override {
        light->on();
    }

    void undo() override {
        light->off();
    }
};

class FanCommand : public ICommand{
private:
    Fan* fan;
public:
    FanCommand(Fan* f){
        fan = f;
    }
    
    void execute() override {
        fan->on();
    }

    void undo() override {
        fan->off();
    }
};

class RemoteController{
private:
    static const int numButtons = 4;
    vector<ICommand*> buttons;
    vector<bool> isPressed;
public:
    RemoteController(): buttons(numButtons,nullptr) , isPressed(numButtons,false){}

    void setCommand(int idx, ICommand* cmd) {
        if (idx >= 0 && idx < numButtons) {
            if (buttons[idx] != nullptr)
                delete buttons[idx];
            buttons[idx] = cmd;
            isPressed[idx] = false;
        }
    }

    void pressButton(int idx) {
        if (idx >= 0 && idx < numButtons && buttons[idx] != nullptr) {
            if (isPressed[idx] == false) {
                buttons[idx]->execute();
            } else {
                buttons[idx]->undo();
            }
            isPressed[idx] = !isPressed[idx];
        } else {
            cout << "No command assigned at button " << idx << endl;
        }
    }
};

int main(){

    Light* light = new Light();
    Fan* fan = new Fan();

    LightCommand* lightCommand = new LightCommand(light);
    FanCommand* fanCommand = new FanCommand(fan);

    RemoteController* remote = new RemoteController();

    remote->setCommand(0,lightCommand);
    remote->setCommand(1,fanCommand);

    cout << "--- Toggling Light Button 0 ---" << endl;
    remote->pressButton(0);  // ON
    remote->pressButton(0);  // OFF

    cout << "--- Toggling Fan Button 1 ---" << endl;
    remote->pressButton(1);  // ON
    remote->pressButton(1);  // OFF

    // Press unassigned button to show default message
    cout << "--- Pressing Unassigned Button 2 ---" << endl;
    remote->pressButton(2);

}