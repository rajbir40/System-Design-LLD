#include<bits/stdc++.h>
using namespace std;

class DocumentElement{
public:
    virtual string render() = 0;
};

class TextElement : public DocumentElement{
private:
    string text;

public:
    TextElement(string text){
        this->text = text;
    }

    string render() override {
        return this->text;
    }

}; 

class ImageElement : public DocumentElement{
private:
    string imagePath;

public:
    ImageElement(string path){
        imagePath = path;
    }

    string render() override {
        return imagePath;
    }

};

class Document{
private:
    vector<DocumentElement*> documentElements;

public:
    void addElement(DocumentElement* element){
        documentElements.push_back(element);
    }

    // Renders the document by concatenating the render output of all elements.
    string render() {
        string result;
        for (auto element : documentElements) {
            result += element->render();
        }
        return result;
    }

};

class Persistance{
public:
    virtual void save(string data) = 0;
};

class fileStorage : public Persistance{
public:
    void save(string data) override {
        // save to file
    }
};

class dbStorage : public Persistance{
public:
    void save(string data) override {
        // Save to DB
    }
};

class DocumentEditor{
private:
    Document* document;
    Persistance* storage;
    string renderedDocument;

public:
    DocumentEditor(Document* doc,Persistance* p){
        document = doc;
        storage = p;
    }

    void addText(string text){
        document->addElement(new TextElement(text));
    }

    void addImage(string imagePath){
        document->addElement(new ImageElement(imagePath));
    }

    string renderDocument(){
        if(renderedDocument.empty()){
            renderedDocument = document->render();
        }
        return renderedDocument;
    }

    void saveDocument(){
        storage->save(renderDocument());
    }
};

int main(){

    Persistance* persistance = new fileStorage();
    Document* document = new Document();
    DocumentEditor* editor = new DocumentEditor(document,persistance);

    editor->addText("Hello, world!");
    editor->addImage("picture.jpg");

    // Render and display the final document.
    cout << editor->renderDocument() << endl;

    editor->saveDocument();

    return 0;

}