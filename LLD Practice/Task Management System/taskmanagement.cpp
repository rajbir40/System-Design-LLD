#include<bits/stdc++.h>
using namespace std;

class User;
class Task;

enum class TaskStatus{
    RUNNING,
    COMPLETED
};

class Task{
public:
    static int idCounter;
    int taskId;

    string title;
    string description;
    int priority;
    TaskStatus status;
    vector<int> assignedUserIds;

    Task(string title,string desc,int prio){
        taskId = idCounter++;
        this->title = title;
        this->description = desc;
        this->priority = prio;
        status = TaskStatus::RUNNING;
    }

    void updateStatus(TaskStatus s){
        status = s;
    }

    void assignUser(int userId){
        assignedUserIds.push_back(userId);
    }
};

int Task::idCounter = 0;

class User{
public:
    static int idCounter;
    int userId;

    string name;
    vector<Task*> assignedTask;

    User(string name){
        userId = idCounter++;
        this->name = name;
    }

    void assignTask(Task* task){
        assignedTask.push_back(task);
    }
};

int User::idCounter = 0;


class Reminder{
public:
    static int idCounter;
    int reminderId;

    int taskId;
    int userId;

    Reminder(int tId,int uId){
        reminderId = idCounter++;
        taskId = tId;
        userId = uId;
    }
};

int Reminder::idCounter = 0;


class TaskHistory{
public:
    static int idCounter;
    int historyId;

    int taskId;
    string action;
    int timestamp;

    TaskHistory(int tId,string action,int time){
        historyId = idCounter++;
        taskId = tId;
        this->action = action;
        timestamp = time;
    }
};

int TaskHistory::idCounter = 0;


class SearchAndFilter{
public:
    virtual vector<Task*> search(vector<Task*>& tasks) = 0;
};



class SearchByPriority : public SearchAndFilter{
    int priority;
public:
    SearchByPriority(int p){
        priority = p;
    }

    vector<Task*> search(vector<Task*>& tasks) override{
        vector<Task*> res;

        for(auto t : tasks){
            if(t->priority == priority)
                res.push_back(t);
        }

        return res;
    }
};



class SearchByUser : public SearchAndFilter{
    int userId;

public:
    SearchByUser(int id){
        userId = id;
    }

    vector<Task*> search(vector<Task*>& tasks) override{

        vector<Task*> res;

        for(auto t : tasks){

            for(int id : t->assignedUserIds){
                if(id == userId){
                    res.push_back(t);
                    break;
                }
            }
        }

        return res;
    }
};


class TaskService{
public:

    Task* createTask(string title,string desc,int prio){
        return new Task(title,desc,prio);
    }

    void deleteTask(Task* task,map<Task*,bool>& allTasks){

        if(allTasks.find(task)==allTasks.end())
            return;

        allTasks.erase(task);
    }

    void assignTask(User* user,Task* task){
        user->assignTask(task);
        task->assignUser(user->userId);
    }

};

class UserService{
public:

    User* registerUser(string name){
        return new User(name);
    }

};

class HistoryService{
public:

    TaskHistory* createHistory(int taskId,string action,int timestamp){
        return new TaskHistory(taskId,action,timestamp);
    }

};

class ReminderService{
public:

    Reminder* createReminder(int taskId,int userId){
        return new Reminder(taskId,userId);
    }

};

class SearchService{
public:

    vector<Task*> search(
        SearchAndFilter* criteria,
        vector<Task*>& tasks
    ){
        return criteria->search(tasks);
    }

};

class TaskManagement{
public:

    vector<User*> registeredUsers;
    map<Task*,bool> allTasks;
    vector<Reminder*> reminders;

    map<Task*,vector<TaskHistory*>> taskHistory;

    TaskService* taskService;
    HistoryService* historyService;
    SearchService* searchService;
    UserService* userService;
    ReminderService* reminderService;


    TaskManagement(){

        taskService = new TaskService();
        historyService = new HistoryService();
        searchService = new SearchService();
        userService = new UserService();
        reminderService = new ReminderService();
    }

    void registerUser(string name){

        User* user = userService->registerUser(name);
        registeredUsers.push_back(user);

    }

    Task* createTask(string title,string desc,int prio){

        Task* task = taskService->createTask(title,desc,prio);
        allTasks[task] = true;

        return task;
    }

    void deleteTask(Task* task){

        taskService->deleteTask(task,allTasks);

    }

    void assignTask(User* user,Task* task){

        taskService->assignTask(user,task);

    }

};

int main(){

    TaskManagement tm;

    tm.registerUser("A");
    tm.registerUser("B");

    Task* t1 = tm.createTask("Task1","Desc",1);

    tm.assignTask(tm.registeredUsers[0],t1);

    cout<<"Done\n";

}