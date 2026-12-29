# include "../../include/sinks/ConsoleSinkImpl.hpp"

void ConsoleSinkImpl :: write(const LogMessage& log){
    std::cout << log << "\n";
}