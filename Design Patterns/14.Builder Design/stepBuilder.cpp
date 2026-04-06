#include<bits/stdc++.h>
using namespace std;

class HttpRequest{
private:
    string url;                     
    string method;                  
    map<string, string> headers;
    map<string,string> queryParams;
    string body;
    int timeout;   
    HttpRequest(){}

public:
    friend class HttpRequestBuilder;

    void execute() {
        cout << "Executing " << method << " request to " << url << endl;
        if (!queryParams.empty()) {
            cout << "Query Parameters:" << endl;
            for (const auto& param : queryParams) {
                cout << "  " << param.first << "=" << param.second << endl;
            }
        }
        cout << "Headers:" << endl;
        for (const auto& header : headers) {
            cout << "  " << header.first << ": " << header.second << endl;
        }
        if (!body.empty()) {
            cout << "Body: " << body << endl;
        }
        cout << "Timeout: " << timeout << " seconds" << endl;
        cout << "Request executed successfully!" << endl;
    }
};

class MethodStep;
class HeaderStep;
class OptionalStep;

class UrlStep{
public:
    virtual MethodStep& withUrl(string url)=0;
};

class MethodStep{
public:
    virtual HeaderStep& withMethod(string m) = 0;
};

class HeaderStep{
public:
    virtual OptionalStep& withHeader(string key,string value) = 0;
};

class OptionalStep{
public:
    virtual OptionalStep& withBody(string body) = 0;
    virtual OptionalStep& withTimeout(int timeout) = 0;
    virtual HttpRequest build() = 0;
};

class HttpRequestBuilder : 
    public UrlStep,
    public MethodStep,
    public HeaderStep,
    public OptionalStep{
private:
    HttpRequest req;
public:
    MethodStep& withUrl(string u){
        req.url = u;
        return *this;
    }
    HeaderStep& withMethod(string m){
        req.method = m;
        return *this;
    }
    OptionalStep& withHeader(string key,string value) {
        req.headers[key] = value;
        return *this;
    }
    OptionalStep& withQueryParams(string key, string value) {
        req.queryParams[key] = value;
        return *this;
    }
    OptionalStep& withBody(string body) {
        req.body = body;
        return *this;
    }
    OptionalStep& withTimeout(int timeout) {
        req.timeout = timeout;
        return *this;
    }
    HttpRequest build() {
        if (req.url.empty()) {
            throw runtime_error("URL cannot be empty");
        }
        return req;
    }
    static UrlStep& getBuilder() {
        return *(new HttpRequestBuilder());
    }
};

int main() {
    HttpRequest request = HttpRequestBuilder::getBuilder()
        .withUrl("https://api.example.com/products")
        .withMethod("POST")
        .withHeader("Content-Type", "application/json")
        .withBody("{\"product\": \"Laptop\", \"price\": 49999}")
        .withTimeout(45)
        .build();

    request.execute(); // Guaranteed to be in a consistent state
}