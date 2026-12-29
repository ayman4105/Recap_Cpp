#include "../include/LogMessage.hpp"

std::ostream& operator<<(std::ostream& os, const LogMessage& log)
{
    os << "[" << log.appName << "] ";
    os << "[" << log.timestamp << "] ";
    os << "[" << log.context << "] ";
    os << "[" << log.severity << "] ";
    os << log.text;

    return os;
}


