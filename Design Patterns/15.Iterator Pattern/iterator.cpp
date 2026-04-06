#include<bits/stdc++.h>
using namespace std;

template<typename T>
class Iterator{
public:
    virtual bool hasNext()=0;
    virtual T next() = 0;
};

template<typename T>
class Iterable{
public:
    virtual Iterator<T>* getIterator() = 0;
};

class LinkedList : public Iterable<int>{
public:
    int data;
    LinkedList* next;
public:
    LinkedList(int data){
        this->data = data;
        this->next = nullptr;
    }
    Iterator<int>* getIterator() override;
};

class Array : public Iterable<int>{
public:
    vector<int> arr;
public:
    Array(vector<int> arr){
        this->arr = arr;
    }
    Iterator<int>* getIterator() override;
};

class LinkedListIterator : public Iterator<int>{
private:
    LinkedList* current;
public:
    LinkedListIterator(LinkedList* head){
        current = head;
    }
    bool hasNext() override {
        return current!=NULL;
    }
    int next() override {
        int val = current->data;
        current = current->next;
        return val;
    }
};

class ArrayIterator : public Iterator<int>{
private:
    vector<int> arr;
    int index = 0;
public:
    ArrayIterator(vector<int> arr){
        this->arr = arr;
    }
    bool hasNext() override {
        return index!=arr.size();
    }
    int next() override {
        return arr[index++];
    }
};

// Attaching Iterators
Iterator<int>* LinkedList::getIterator() {
    return new LinkedListIterator(this);
}

Iterator<int>* Array::getIterator() {
    return new ArrayIterator(arr);
}

int main(){

    // LinkedList* list = new LinkedList(1);
    // list->next = new LinkedList(2);
    // list->next->next = new LinkedList(3);

    // Iterator<int>* it = list->getIterator();

    // while(it->hasNext()){
    //     cout<<it->next()<<" ";
    // }

    Array arr({1,2,3,4});
    Iterator<int>* it = arr.getIterator();

    while(it->hasNext()){
        cout<<it->next()<<" ";
    }

}