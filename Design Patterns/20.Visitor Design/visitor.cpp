#include<bits/stdc++.h>
using namespace std;

class Textfile;
class Imagefile;
class Videofile;

class IVisitor{
public:
    virtual void visit(Textfile* t) = 0;
    virtual void visit(Imagefile* i) = 0;
    virtual void visit(Videofile* v) = 0;
};

class SizeCompress : public IVisitor{
public:
    void visit(Textfile* t) override {
        cout<<"Compressig the size of textfile"<<endl;
    }
    void visit(Imagefile* i) override {
        cout<<"Compressig the size of imagefile"<<endl;
    }
    void visit(Videofile* v) override {
        cout<<"Compressig the size of videofile"<<endl;
    }
};

class DocumentEditor{
public: 
    virtual void accept(IVisitor* v) = 0;
};

class Textfile : public DocumentEditor{
public:
    Textfile() {
        cout<<"I am a text file"<<endl;
    }
    void accept(IVisitor* v) override {
        v->visit(this);
    }
};

class Imagefile : public DocumentEditor{
public:
    Imagefile() {
        cout<<"I am a text file"<<endl;
    }
    void accept(IVisitor* v) override {
        v->visit(this);
    }
};

class Videofile : public DocumentEditor{
public:
    Videofile() {
        cout<<"I am a text file"<<endl;
    }
    void accept(IVisitor* v) override {
        v->visit(this);
    }
};

int main(){

    Textfile* textfile = new Textfile();
    textfile->accept(new SizeCompress()); 

}