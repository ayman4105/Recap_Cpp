#include <iostream>
#include <string>
#include "include/LogMessage.hpp"
#include"include/sinks/ConsoleSinkImpl.hpp"
#include"include/sinks/FileSinkImpl.hpp"
#include"include/LogManager.hpp"


int main(){
    LogMessage log("TelemetryApp" , "18:30:45", "CPU", "WARNING" , "CPU usage is 85%");
    LogMessage log1("TelemetryApp" , "18:30:46", "GPU", "CRITICAL" , "GPU usage is 99%");
    LogMessage log2("TelemetryApp" , "18:30:47", "RAM", "INFO" , "RAM usage is 50%");


    ConsoleSinkImpl console;
    FileSinkImpl file("text.txt");

    LogManager manager;
    manager.addSink(&console);
    manager.addSink(&file);

    manager.log(log);
    manager.log(log1);
    manager.log(log2);



}