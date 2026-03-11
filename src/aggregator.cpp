#include "aggregator.hpp"
#include <iostream>
#include <iomanip>
#include <algorithm>

namespace logagg {

Aggregator::Aggregator() : time_bucket_(TimeBucket::NONE) {
}

void Aggregator::set_time_bucket(TimeBucket bucket) {
    time_bucket_ = bucket;
}

void Aggregator::set_pattern(const std::string& pattern) {
    try {
        custom_pattern_ = std::regex(pattern, std::regex::icase);
    } catch (const std::regex_error& e) {
        throw std::runtime_error("Invalid regex pattern: " + std::string(e.what()));
    }
}

std::string Aggregator::get_time_bucket_key(const std::string& timestamp) {
    if (timestamp.empty() || timestamp.length() < 16) {
        return "unknown";
    }
    
    switch (time_bucket_) {
        case TimeBucket::HOURLY:
            return timestamp.substr(0, 13) + ":00";
        case TimeBucket::MINUTE:
            return timestamp.substr(0, 16);
        default:
            return timestamp;
    }
}

void Aggregator::count_by_level(const std::vector<LogEntry>& entries, AggregationResult& result) {
    for (const auto& entry : entries) {
        result.level_counts[entry.level]++;
    }
}

void Aggregator::count_by_time(const std::vector<LogEntry>& entries, AggregationResult& result) {
    if (time_bucket_ == TimeBucket::NONE) {
        return;
    }
    
    for (const auto& entry : entries) {
        std::string key = get_time_bucket_key(entry.timestamp);
        result.time_distribution[key]++;
    }
}

void Aggregator::count_by_pattern(const std::vector<LogEntry>& entries, AggregationResult& result) {
    if (!custom_pattern_.has_value()) {
        return;
    }
    
    for (const auto& entry : entries) {
        if (std::regex_search(entry.raw_line, custom_pattern_.value())) {
            std::smatch match;
            std::string key = "pattern_match";
            if (std::regex_search(entry.raw_line, match, custom_pattern_.value())) {
                key = match[0].str();
            }
            result.pattern_matches[key]++;
        }
    }
}

AggregationResult Aggregator::aggregate(const std::vector<LogEntry>& entries) {
    AggregationResult result;
    result.total_entries = entries.size();
    
    count_by_level(entries, result);
    count_by_time(entries, result);
    count_by_pattern(entries, result);
    
    return result;
}

void Aggregator::print_results(const AggregationResult& result) {
    std::cout << "\n=== Log Analysis Summary ===\n";
    std::cout << "Total entries: " << result.total_entries << "\n\n";
    
    std::cout << "=== Log Level Distribution ===\n";
    const LogLevel levels[] = {LogLevel::ERROR, LogLevel::WARN, LogLevel::INFO, LogLevel::DEBUG, LogLevel::UNKNOWN};
    for (auto level : levels) {
        auto it = result.level_counts.find(level);
        size_t count = (it != result.level_counts.end()) ? it->second : 0;
        if (count > 0) {
            std::cout << std::setw(8) << std::left << LogParser::level_to_string(level) 
                      << ": " << count << " entries\n";
        }
    }
    
    if (!result.time_distribution.empty()) {
        std::cout << "\n=== Time Distribution ===\n";
        std::vector<std::pair<std::string, size_t>> sorted_times(
            result.time_distribution.begin(), result.time_distribution.end());
        std::sort(sorted_times.begin(), sorted_times.end());
        
        for (const auto& [time, count] : sorted_times) {
            std::cout << time << " - " << count << " entries\n";
        }
    }
    
    if (!result.pattern_matches.empty()) {
        std::cout << "\n=== Pattern Matches ===\n";
        size_t total_matches = 0;
        for (const auto& [pattern, count] : result.pattern_matches) {
            std::cout << "\"" << pattern << "\" - " << count << " occurrences\n";
            total_matches += count;
        }
        std::cout << "Total matches: " << total_matches << "\n";
    }
    
    std::cout << "\n";
}

}
