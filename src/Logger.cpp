#include"Logger.h"
#include<iostream>
#include<ctime>
#include<string>
//extern declaration for access from diff file
std::vector<LogEntry> Logger::messages;

std::string currentTime()
{
    std::time_t now = std::time(nullptr);
    std::tm *local = std::localtime(&now);
    std::string output(30,'\0');// array of 30 bytes
    std::strftime(&output[0],output.size(),"%d/%m/%Y %H:%M:%S",local);
    return output;

}
void Logger::Log(const std::string &message)
{   //TODO: print on console the message
    //LOG: [ 12/0ct/2026 09:30:17 ] - message
    //display this in green
    LogEntry logEntry; //creating a struct var
    logEntry.type=LOG_INFO;

    logEntry.message= "LOG: ["+ currentTime() + "]: "+message;
    std::cout<<"\x1B[32m"<<logEntry.message<<"\033[0m"<<std::endl;
    
    //add the logEntry to the array
    
    messages.push_back(logEntry);
}
void Logger::Err(const std::string &message)
{   //TODO: print on console the message
    //ERR: [ 12/0ct/2026 09:30:17 ] - message
    //display this in red
    LogEntry logEntry; //creating a struct var
    logEntry.type=LOG_ERROR;

    logEntry.message= "ERR: ["+ currentTime() + "]: "+message;
    std::cout<<"\x1B[91m"<<logEntry.message<<"\033[0m"<<std::endl;
    
    //add the logEntry to the array
    
    messages.push_back(logEntry);

}