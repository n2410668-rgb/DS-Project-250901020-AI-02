/**
 * @file memory_utils.h
 * @brief Memory usage of the running program, in megabytes.
 *
 * The operating system keeps these numbers, so the code differs per system:
 *   Windows : GetProcessMemoryInfo()   (compile with -lpsapi when using g++)
 *   Linux   : the file /proc/self/status
 * On any other system both functions return 0.
 *
 * currentMemoryMB() : memory the program uses right now
 * peakMemoryMB()    : the highest memory the program has used since it started
 */
#pragma once
#include <iostream>
#include <cstdlib>

#ifdef _WIN32
    #ifndef NOMINMAX
    #define NOMINMAX
    #endif
    #include <windows.h>
    #include <psapi.h>
    #ifdef _MSC_VER
    #pragma comment(lib, "psapi.lib")
    #endif

    double currentMemoryMB() {
        PROCESS_MEMORY_COUNTERS info;
        GetProcessMemoryInfo(GetCurrentProcess(), &info, sizeof(info));
        return (double)info.WorkingSetSize / (1024.0 * 1024.0);
    }

    double peakMemoryMB() {
        PROCESS_MEMORY_COUNTERS info;
        GetProcessMemoryInfo(GetCurrentProcess(), &info, sizeof(info));
        return (double)info.PeakWorkingSetSize / (1024.0 * 1024.0);
    }
#else
    #include <fstream>
    #include <string>

    // Reads one value (in kilobytes) from /proc/self/status, for example "VmRSS:".
    double readStatusKB(const char* key, int keyLength) {
        std::ifstream file("/proc/self/status");
        std::string line;
        while (std::getline(file, line)) {
            if (line.compare(0, keyLength, key) == 0) {
                return (double)atoi(line.c_str() + keyLength);
            }
        }
        return 0;
    }

    double currentMemoryMB() {
        return readStatusKB("VmRSS:", 6) / 1024.0;
    }

    double peakMemoryMB() {
        return readStatusKB("VmHWM:", 6) / 1024.0;
    }
#endif
