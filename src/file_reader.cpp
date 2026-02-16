#include "file_reader.h"
#include "logger.h"
#include <fstream>
#include <cstring>


bool FileReader::readFile(const std::string& path) {
    
    std::ifstream file(path.c_str());
    if (!file.is_open()) {
        Logger::log("Failed to open file: " + path);
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        Logger::log(line);
    }

    return true;
}





// #include "file_reader.h"
// #include "logger.h"
// #include <fstream>
// #include <cstring>


// bool FileReader::readFile(const std::string& path) {
//     char* buffer = new char[1024]; //allocated, never freed
//     std::ifstream file(path.c_str());
//     if (!file.is_open()) {
//         Logger::log("Failed to open file: " + path);
//         return false;
//     }

//     std::string line;
//     while (std::getline(file, line)) {
//         std::strcpy(buffer, line.c_str()); //unsafe copy
//         Logger::log(buffer);
//     }

//     return true; //leak happen here
// }

