#pragma once


#pragma warning(disable: 4251)

#pragma warning(disable: 4996)


#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <mutex>


/**
 * @brief Defines the LIB_API macro to handle symbol export/import in DLLs.
 */
#ifdef _WINDOWS
#ifdef SIMPLEDYNLIB_EXPORTS
#define LIB_API __declspec(dllexport)
#else
#define LIB_API __declspec(dllimport)
#endif
#else
#define LIB_API
#endif


/**
 * @brief Namespace for managing file and console logging.
 */
namespace Logger {
    // Inline functions to avoid DLL issues
    inline void writeToFile(const std::string& level, const std::string& message) {
        static std::ofstream logFile;
        static std::mutex logMutex;
        static bool initialized = false;
        
        std::lock_guard<std::mutex> lock(logMutex);
        
        // Initialize log file on first use
        if (!initialized) {
            auto t = std::time(nullptr);
            struct tm tm_buf;
            localtime_s(&tm_buf, &t);
            std::ostringstream oss;
            oss << "client_log_" << std::put_time(&tm_buf, "%Y%m%d_%H%M%S") << ".txt";
            logFile.open(oss.str(), std::ios::out | std::ios::app);
            initialized = true;
        }
        
        // Get timestamp
        auto t = std::time(nullptr);
        struct tm tm_buf;
        localtime_s(&tm_buf, &t);
        std::ostringstream timestamp;
        timestamp << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");
        
        // Write to file
        if (logFile.is_open()) {
            logFile << "[" << timestamp.str() << "] [" << level << "] " << message << std::endl;
            logFile.flush();
        }
    }
}


 /**
  * @brief Enables or disables debug messages.
  */
#ifndef _DEBUG
#define _DEBUG
#endif
#ifdef _DEBUG
#define DEBUG(message) \
    { \
        std::ostringstream oss_debug; \
        oss_debug << message; \
        std::cout << "[DEBUG] " << oss_debug.str() << std::endl; \
        Logger::writeToFile("DEBUG", oss_debug.str()); \
    }
#else
#define DEBUG(message)
#endif


  /**
   * @brief Macro for printing warning messages.
   */
#define WARNING(message) \
    { \
        std::ostringstream oss_warn; \
        oss_warn << message; \
        std::cout << "[WARNING] " << oss_warn.str() << std::endl; \
        Logger::writeToFile("WARNING", oss_warn.str()); \
    }


   /**
    * @brief Macro for printing error messages.
    * @note Renamed to LOG_ERROR to avoid conflict with Windows ERROR macro
    */
#define LOG_ERROR(message) \
    { \
        std::ostringstream oss_err; \
        oss_err << message; \
        std::cerr << "[ERROR] " << oss_err.str() << std::endl; \
        Logger::writeToFile("ERROR", oss_err.str()); \
    }
