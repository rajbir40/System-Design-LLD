#include<bits/stdc++.h>
using namespace std;

class FileSystem{
public:
    virtual void ls() = 0;            
    virtual void openAll() = 0;      
    virtual int getSize() = 0;                  
    virtual FileSystem* cd(string name) = 0; 
    virtual string getName() = 0;
    virtual bool isFolder() = 0;
};

class File : public FileSystem{
public:
    string name;
    int size;
public:
    File(string n,int s){
        name = n;
        size = s;
    }

    int getSize() override {
        return size;
    }

    string getName() override {
        return name;
    }

    bool isFolder() override {
        return false;
    }

    void ls() override {
        cout<<"/"+name;
    }

    void openAll() override {
        cout<<"/"+name<<endl;
    }

    FileSystem* cd(string name) override {
        return nullptr;
    }
};

class Folder : public FileSystem{
public:
    string name;
    vector<FileSystem*> children;
public: 
    Folder(string name){
        this->name = name;
    }

    void add(FileSystem* item) {
        children.push_back(item);
    }

    void ls() override {
        for(auto it : children){
            if(it->isFolder()){
                cout<<"/"+it->getName()<<"/"<<endl;
            }
            else{
                cout<<"/"+it->getName()<<endl;
            }
        }
    }

    void openAll() override {
        cout<<"/"<<name<<endl;
        for(auto it : children){
            it->openAll();
        }
    }  

    int getSize() override {
        int size = 0;
        for(auto it : children){
            size+=it->getSize();
        }
        return size;
    }     

    FileSystem* cd(string target) override {
        for(auto child : children){
            if(child->isFolder() && child->getName()==target){
                return child;
            }
        }
        return nullptr;
    } 

    string getName() override {
        return name;
    }

    bool isFolder() override {
        return true;
    }
};

int main() {
    // Build file system
    Folder* root = new Folder("root");
    root->add(new File("file1.txt", 1));
    root->add(new File("file2.txt", 1));

    Folder* docs = new Folder("docs");
    docs->add(new File("resume.pdf", 1));
    docs->add(new File("notes.txt", 1));
    root->add(docs);

    Folder* images = new Folder("images");
    images->add(new File("photo.jpg", 1));
    root->add(images);

    root->ls();
    cout<<endl;
    docs->ls();
    cout<<endl;

    root->openAll();

    FileSystem* cwd = root->cd("docs");
    if (cwd != nullptr) {
        cwd->ls();
    } else {
        cout << "\n Could not cd into docs \n";
    }

     cout << root->getSize();

    // Cleanup
    delete root;
    return 0;
}