#include"../../include/sinks/FileSinkImpl.hpp"
#include <iostream>

FileSinkImpl::FileSinkImpl(const std::string& filename)
    : file(filename, std::ios::app)
{
    if (!file.is_open())
    {
        std::cerr << "Error: Cannot open file: " << filename << '\n';
    }
}

void FileSinkImpl::write(const LogMessage& log)
{
    if (!file.is_open())
    {
        std::cerr << "Error: File is not open\n";
        return;
    }

    file << log << '\n';

    if (file.fail())
    {
        std::cerr << "Error: Failed to write log\n";
    }
}