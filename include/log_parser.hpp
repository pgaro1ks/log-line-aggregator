#ifndef LOG_PARSER_HPP
#define LOG_PARSER_HPP

#include <string>
#include <vector>
#include <regex>
#include <map>
#include <ctime>

namespace logagg {

enum class LogLevel {
    ERROR,
    WARN,
    INFO,
    DEBUG,
    UNKNOWN
};

struct LogEntry {
    std::string timestamp;
    LogLevel level;
    std::string message;
    std::string raw_line;
    size_t line_number = 0;
    
    bool isValid() const {
        return !raw_line.empty();
    }
};

class LogParser {
public:
    LogParser();
    
    std::vector<LogEntry> parseFile(const std::string& filepath);
    LogEntry parseLine(const std::string& line);
    
    void addTimestampPattern(const std::string& pattern);
    void addCustomLevelPattern(LogLevel level, const std::string& pattern);

private:
    std::string extractTimestamp(const std::string& line);
    LogLevel extractLevel(const std::string& line);
    std::string extractMessage(const std::string& line);
    
    std::vector<std::regex> timestamp_patterns_;
    std::map<LogLevel, std::regex> level_patterns_;
};

std::string logLevelToString(LogLevel level);

} // namespace logagg

#endif // LOG_PARSER_HPP
