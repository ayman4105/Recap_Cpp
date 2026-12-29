#pragma once
#include "../LogMessage.hpp"

class ILogSink {
    public:
        virtual void write(const LogMessage& log) = 0 ;
        virtual ~ILogSink() = default;

};