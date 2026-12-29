#pragma once
#include <iostream>
#include <string>
#include<ostream>

class LogMessage {
    private:
        std::string appName;
        std::string timestamp;
        std::string context;
        std::string severity;
        std::string text;

    public:
        LogMessage(std::string appName, std::string timestamp, std::string context, std::string severity, std::string text)
            : appName(appName), timestamp(timestamp), context(context), severity(severity), text(text) {}

        friend std::ostream& operator<<(std::ostream& os ,const LogMessage& log);
};

