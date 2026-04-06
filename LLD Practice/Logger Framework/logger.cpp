#include <bits/stdc++.h>
using namespace std;

enum class LogLevel {
    DEBUG = 0,
    INFO,
    WARNING,
    ERROR,
    FATAL
};

// ================= LOG MESSAGE =================
class LoggingMessage {
public:
    LogLevel level;
    string message;
    time_t timestamp;

    LoggingMessage(LogLevel level, const string& msg) {
        this->level = level;
        this->message = msg;
        this->timestamp = time(nullptr);
    }
};

// ================= FORMATTER =================
class Formatter {
public:
    virtual string format(const LoggingMessage& msg) = 0;
    virtual ~Formatter() {}
};

class SimpleFormatter : public Formatter {
public:
    string levelToString(LogLevel level) {
        switch (level) {
            case LogLevel::DEBUG: return "DEBUG";
            case LogLevel::INFO: return "INFO";
            case LogLevel::WARNING: return "WARNING";
            case LogLevel::ERROR: return "ERROR";
            case LogLevel::FATAL: return "FATAL";
        }
        return "";
    }

    string format(const LoggingMessage& msg) override {
        string timeStr = ctime(&msg.timestamp);
        timeStr.pop_back(); // remove newline

        return "[" + levelToString(msg.level) + "] [" + timeStr + "] " + msg.message;
    }
};

// ================= APPENDER =================
class LogAppender {
protected:
    Formatter* formatter;

public:
    LogAppender(Formatter* formatter) {
        this->formatter = formatter;
    }

    virtual void append(const LoggingMessage& msg) = 0;
    virtual ~LogAppender() {}
};

// ================= CONSOLE APPENDER =================
class ConsoleAppender : public LogAppender {
public:
    ConsoleAppender(Formatter* formatter) : LogAppender(formatter) {}

    void append(const LoggingMessage& msg) override {
        cout << formatter->format(msg) << endl;
    }
};

// ================= FILE APPENDER =================
class FileAppender : public LogAppender {
private:
    string filename;

public:
    FileAppender(const string& filename, Formatter* formatter)
        : LogAppender(formatter), filename(filename) {}

    void append(const LoggingMessage& msg) override {
        ofstream file(filename, ios::app);
        if (file.is_open()) {
            file << formatter->format(msg) << endl;
            file.close();
        }
    }
};

// ================= DATABASE APPENDER (SIMULATED) =================
class DatabaseAppender : public LogAppender {
public:
    DatabaseAppender(Formatter* formatter) : LogAppender(formatter) {}

    void append(const LoggingMessage& msg) override {
        // Simulate DB write
        cout << "[DB] " << formatter->format(msg) << endl;
    }
};

// ================= LOGGER =================
class Logger {
private:
    LogLevel currentLevel;
    vector<LogAppender*> appenders;
    mutex mtx; // thread safety

public:
    Logger(LogLevel level = LogLevel::INFO) {
        currentLevel = level;
    }

    void setLogLevel(LogLevel level) {
        currentLevel = level;
    }

    void addAppender(LogAppender* appender) {
        appenders.push_back(appender);
    }

    void removeAppender(LogAppender* appender) {
        appenders.erase(remove(appenders.begin(), appenders.end(), appender), appenders.end());
    }

    void log(LogLevel level, const string& message) {
        // filtering
        if (level < currentLevel) return;

        lock_guard<mutex> lock(mtx); // thread-safe

        LoggingMessage logMsg(level, message);

        for (auto appender : appenders) {
            appender->append(logMsg);
        }
    }
};

// ================= MAIN =================
int main() {
    Formatter* formatter = new SimpleFormatter();

    LogAppender* consoleAppender = new ConsoleAppender(formatter);
    LogAppender* fileAppender = new FileAppender("logs.txt", formatter);
    LogAppender* dbAppender = new DatabaseAppender(formatter);

    Logger logger(LogLevel::DEBUG);

    logger.addAppender(consoleAppender);
    logger.addAppender(fileAppender);
    logger.addAppender(dbAppender);

    logger.log(LogLevel::INFO, "Application started");
    logger.log(LogLevel::DEBUG, "Debugging mode ON");
    logger.log(LogLevel::ERROR, "Something went wrong");

    return 0;
}