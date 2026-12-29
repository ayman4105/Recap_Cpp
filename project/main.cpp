#include <iostream>
#include <string>
#include "include/LogMessage.hpp"
#include"include/sinks/ConsoleSinkImpl.hpp"

int main(){
    LogMessage log("TelemetryApp " , "18:30:45 ", "CPU ", "WARNING " , "CPU usage is 85%");

    ConsoleSinkImpl console;
    console.write(log);

}