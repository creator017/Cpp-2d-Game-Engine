#ifndef LOGGER_H
#define LOGGER_H

#include<string>

class Logger
{
    private:

    public:
    //TODO: basic logging methods

    static void Log(const std::string &message);//avoid passing whole string
    static void Err(const std::string &message);



};
#endif