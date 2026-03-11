#ifndef AGGREGATOR_HPP
#define AGGREGATOR_HPP

#include "log_parser.hpp"
#include <map>
#include <string>
#include <vector>
#include <regex>

namespace logagg {

enum class TimeBucket {
    NONE,
    MINUTE,
    HOURLY
};

struct AggregationResult {
    std::map<LogLevel, size_t> level_counts;
    std::map<std::string, size_t> time_distribution;
    std::map<std::string, size_t> pattern_matches;
    size_t total_entries;
};

class Aggregator {
public:
    Aggregator();
    
    void set_time_bucket(TimeBucket bucket);
    void set_pattern(const std::string& pattern);
    
    AggregationResult aggregate(const std::vector<LogEntry>& entries);
    void print_results(const AggregationResult& result);

private:
    TimeBucket time_bucket_;
    std::optional<std::regex> custom_pattern_;
    
    std::string get_time_bucket_key(const std::string& timestamp);
    void count_by_level(const std::vector<LogEntry>& entries, AggregationResult& result);
    void count_by_time(const std::vector<LogEntry>& entries, AggregationResult& result);
    void count_by_pattern(const std::vector<LogEntry>& entries, AggregationResult& result);
};

}

#endif
