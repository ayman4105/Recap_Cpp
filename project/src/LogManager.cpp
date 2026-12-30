#include "../include/LogManager.hpp"

void LogManager::addSink(ILogSink* sink)
{
    if(sink == nullptr){
        std::cerr << "Error: Invalid sink\n";
        return;
    }
    sinks.push_back(sink);
}

void LogManager::log(const LogMessage& msg)
{
    // Store the message in the buffer
    buffer.push_back(msg);

    // Send the message to all registered sinks
    for(auto& sink : sinks){
        sink->write(msg);
    }
}