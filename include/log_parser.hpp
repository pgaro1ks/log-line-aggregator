#ifndef LOG_PARSER_HPP
#define LOG_PARSER_HPP

#include <string>
#include <vector>
#include <regex>
#include <optional>

namespace logagg {

enum class LogLevel {
    DEBUG,
    INFO,
    WARN,
    ERROR,
    UNKNOWN
};

struct LogEntry {
    std::string timestamp;
    LogLevel level;
    std::string message;
    std::string raw_line;
};

class LogParser {
public:
    LogParser();
    
    std::optional<LogEntry> parse_line(const std::string& line);
    std::vector<LogEntry> parse_file(const std::string& filepath);
    
    static std::string level_to_string(LogLevel level);
    static LogLevel string_to_level(const std::string& str);

private:
    std::regex timestamp_pattern_;
    std::regex level_pattern_;
    
    std::string extract_timestamp(const std::string& line);
    LogLevel extract_level(const std::string& line);
    std::string extract_message(const std::string& line);
};

}

#endif
