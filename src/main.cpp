// #include "file_reader.h"
// #include "logger.h"
// #include <windows.h>

// int main() {
//     Logger::log("Service starting...");
//     Sleep(1000); // Windows-only

//     FileReader reader;
//     reader.readFile("data\\input.txt"); // Windows path

//     Logger::log("Service exiting...");
//     return 0;
// }










#include "file_reader.h"
#include "logger.h"
#ifdef ARCH_WINDOWS
#include <windows.h>
#else
//SECOND PHASE
#include<thread>
#include<chrono>
#endif


int main() {
    Logger::log("Service starting...");

    std::this_thread::sleep_for(std::chrono::milliseconds(1000)); // Cross-platform sleep

    FileReader reader;
    reader.readFile("data/input.txt"); // Cross-platform path

    Logger::log("Service exiting...");
    return 0;
}
