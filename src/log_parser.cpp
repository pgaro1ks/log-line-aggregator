#include "log_parser.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>

namespace logagg {

LogParser::LogParser()
    : timestamp_pattern_(R"((\d{4}-\d{2}-\d{2}[T\s]\d{2}:\d{2}:\d{2}))"),
      level_pattern_(R"(\b(DEBUG|INFO|WARN|WARNING|ERROR|ERR)\b)", std::regex::icase) {
}

std::string LogParser::level_to_string(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG: return "DEBUG";
        case LogLevel::INFO:  return "INFO";
        case LogLevel::WARN:  return "WARN";
        case LogLevel::ERROR: return "ERROR";
        default:              return "UNKNOWN";
    }
}

LogLevel LogParser::string_to_level(const std::string& str) {
    std::string upper = str;
    std::transform(upper.begin(), upper.end(), upper.begin(), ::toupper);
    
    if (upper == "DEBUG") return LogLevel::DEBUG;
    if (upper == "INFO")  return LogLevel::INFO;
    if (upper == "WARN" || upper == "WARNING") return LogLevel::WARN;
    if (upper == "ERROR" || upper == "ERR") return LogLevel::ERROR;
    return LogLevel::UNKNOWN;
}

std::string LogParser::extract_timestamp(const std::string& line) {
    std::smatch match;
    if (std::regex_search(line, match, timestamp_pattern_)) {
        return match[1].str();
    }
    return "";
}

LogLevel LogParser::extract_level(const std::string& line) {
    std::smatch match;
    if (std::regex_search(line, match, level_pattern_)) {
        return string_to_level(match[1].str());
    }
    return LogLevel::UNKNOWN;
}

std::string LogParser::extract_message(const std::string& line) {
    std::smatch match;
    std::string result = line;
    
    if (std::regex_search(line, match, timestamp_pattern_)) {
        result = match.suffix().str();
    }
    
    if (std::regex_search(result, match, level_pattern_)) {
        result = match.suffix().str();
    }
    
    size_t start = result.find_first_not_of(" \t:]-");
    if (start != std::string::npos) {
        result = result.substr(start);
    }
    
    return result;
}

std::optional<LogEntry> LogParser::parse_line(const std::string& line) {
    if (line.empty() || line.find_first_not_of(" \t\n\r") == std::string::npos) {
        return std::nullopt;
    }
    
    LogEntry entry;
    entry.raw_line = line;
    entry.timestamp = extract_timestamp(line);
    entry.level = extract_level(line);
    entry.message = extract_message(line);
    
    return entry;
}

std::vector<LogEntry> LogParser::parse_file(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filepath);
    }
    
    std::vector<LogEntry> entries;
    std::string line;
    
    while (std::getline(file, line)) {
        auto entry = parse_line(line);
        if (entry.has_value()) {
            entries.push_back(std::move(entry.value()));
        }
    }
    
    return entries;
}

}
