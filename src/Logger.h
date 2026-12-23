#ifndef LOGGER_H
#define LOGGER_H

#include<string>
#include<vector>
enum LogType{
    LOG_INFO,
    LOG_WARNING,
    LOG_ERROR
};
struct LogEntry
{
    LogType type;
    std::string message;
};
class Logger
{
    private:

    public:
    //TODO: basic logging methods
    static std::vector<LogEntry> messages;
    static void Log(const std::string &message);//avoid passing whole string
    static void Err(const std::string &message);



};
#endif