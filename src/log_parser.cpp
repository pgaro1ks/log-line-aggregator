#include "log_parser.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>

namespace logagg {

LogParser::LogParser() {
    // Initialize default timestamp patterns
    timestamp_patterns_ = {
        std::regex(R"((\d{4}-\d{2}-\d{2}[T ]\d{2}:\d{2}:\d{2}))"),  // ISO format
        std::regex(R"((\d{2}/\d{2}/\d{4} \d{2}:\d{2}:\d{2}))"),     // US format
        std::regex(R"((\w{3} \d{1,2} \d{2}:\d{2}:\d{2}))"),         // Syslog format
        std::regex(R"(\[(\d{2}:\d{2}:\d{2})\])")                    // Simple time format
    };
    
    // Initialize level patterns
    level_patterns_ = {
        {LogLevel::ERROR, std::regex(R"(\b(ERROR|ERR|FATAL|CRITICAL)\b)", std::regex::icase)},
        {LogLevel::WARN, std::regex(R"(\b(WARN|WARNING)\b)", std::regex::icase)},
        {LogLevel::INFO, std::regex(R"(\b(INFO|NOTICE)\b)", std::regex::icase)},
        {LogLevel::DEBUG, std::regex(R"(\b(DEBUG|TRACE|VERBOSE)\b)", std::regex::icase)}
    };
}

std::vector<LogEntry> LogParser::parseFile(const std::string& filepath) {
    std::vector<LogEntry> entries;
    std::ifstream file(filepath);
    
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + filepath);
    }
    
    std::string line;
    size_t line_number = 0;
    
    while (std::getline(file, line)) {
        line_number++;
        
        // Skip empty lines and whitespace-only lines
        if (line.empty()) {
            continue;
        }
        
        // Trim whitespace
        size_t start = line.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) {
            continue;  // Line contains only whitespace
        }
        size_t end = line.find_last_not_of(" \t\r\n");
        line = line.substr(start, end - start + 1);
        
        if (line.empty()) {
            continue;
        }
        
        try {
            LogEntry entry = parseLine(line);
            entry.line_number = line_number;
            entries.push_back(std::move(entry));
        } catch (const std::exception& e) {
            // Log parsing error but continue with other lines
            continue;
        }
    }
    
    return entries;
}

LogEntry LogParser::parseLine(const std::string& line) {
    LogEntry entry;
    entry.raw_line = line;
    entry.timestamp = extractTimestamp(line);
    entry.level = extractLevel(line);
    entry.message = extractMessage(line);
    
    return entry;
}

std::string LogParser::extractTimestamp(const std::string& line) {
    for (const auto& pattern : timestamp_patterns_) {
        std::smatch match;
        if (std::regex_search(line, match, pattern)) {
            if (match.size() > 1) {
                return match[1].str();
            }
            return match[0].str();
        }
    }
    return "";
}

LogLevel LogParser::extractLevel(const std::string& line) {
    for (const auto& [level, pattern] : level_patterns_) {
        if (std::regex_search(line, pattern)) {
            return level;
        }
    }
    return LogLevel::UNKNOWN;
}

std::string LogParser::extractMessage(const std::string& line) {
    std::string message = line;
    
    // Remove timestamp if present
    for (const auto& pattern : timestamp_patterns_) {
        message = std::regex_replace(message, pattern, "");
    }
    
    // Remove log level if present
    for (const auto& [level, pattern] : level_patterns_) {
        message = std::regex_replace(message, pattern, "");
    }
    
    // Clean up extra whitespace and brackets
    message = std::regex_replace(message, std::regex(R"(^[\s\[\]\-:]+)"), "");
    message = std::regex_replace(message, std::regex(R"([\s]+$)"), "");
    message = std::regex_replace(message, std::regex(R"(\s{2,})"), " ");
    
    return message;
}

void LogParser::addTimestampPattern(const std::string& pattern) {
    timestamp_patterns_.push_back(std::regex(pattern));
}

void LogParser::addCustomLevelPattern(LogLevel level, const std::string& pattern) {
    level_patterns_[level] = std::regex(pattern, std::regex::icase);
}

std::string logLevelToString(LogLevel level) {
    switch (level) {
        case LogLevel::ERROR: return "ERROR";
        case LogLevel::WARN: return "WARN";
        case LogLevel::INFO: return "INFO";
        case LogLevel::DEBUG: return "DEBUG";
        case LogLevel::UNKNOWN: return "UNKNOWN";
        default: return "UNKNOWN";
    }
}

} // namespace logagg
