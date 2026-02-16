// #include "logger.h"

// #include <windows.h>
// #include <iostream>

// void Logger::log(const std::string& msg) {
//     SYSTEMTIME time;
//     GetLocalTime(&time);

//     std::cout << "[" 
//               << time.wHour << ":" 
//               << time.wMinute << ":" 
//               << time.wSecond << "] "
//               << msg << std::endl;
// }



#include "logger.h"

#ifdef ARCH_WINDOWS
#include <windows.h>
#else
#include <chrono>   
#include<ctime>
#endif
#include <iostream>

void Logger::log(const std::string& msg) {
#ifdef ARCH_WINDOWS
    SYSTEMTIME time;
    GetLocalTime(&time);
#else
    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    std::tm timeinfo;
    localtime_r(&now_c, &timeinfo);
#endif

    std::cout << "[" 
              << timeinfo.tm_hour << ":" 
              << timeinfo.tm_min << ":" 
              << timeinfo.tm_sec << "] "
              << msg << std::endl;
}
