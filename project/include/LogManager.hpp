#pragma once 
#include<vector>
#include"LogMessage.hpp"
#include"sinks/ILogSink.hpp"

class LogManager{
    private:
        std::vector<ILogSink*> sinks;
        std::vector<LogMessage> buffer;

    public:
        void addSink(ILogSink* sink);
        void log(const LogMessage& msg);

};