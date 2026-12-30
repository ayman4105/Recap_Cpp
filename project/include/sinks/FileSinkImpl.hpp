#pragma once 
#include<fstream>
#include "ILogSink.hpp"

class FileSinkImpl : public ILogSink{
    private:
        std::ofstream file;
    public:
        FileSinkImpl(const std::string& filename);
        void write(const LogMessage& log) override;
        ~FileSinkImpl() override = default;

};
