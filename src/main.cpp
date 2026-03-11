#include "log_parser.hpp"
#include "aggregator.hpp"
#include <iostream>
#include <string>
#include <cstring>

void print_usage(const char* program_name) {
    std::cout << "Usage: " << program_name << " -f <logfile> [options]\n"
              << "\nOptions:\n"
              << "  -f, --file <path>     Input log file path (required)\n"
              << "  -t, --time <mode>     Time bucketing: 'hourly' or 'minute'\n"
              << "  -p, --pattern <regex> Custom regex pattern to filter/group\n"
              << "  -h, --help            Show this help message\n";
}

int main(int argc, char* argv[]) {
    std::string filepath;
    std::string time_mode;
    std::string pattern;
    
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "-h") == 0 || std::strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        }
        if ((std::strcmp(argv[i], "-f") == 0 || std::strcmp(argv[i], "--file") == 0) && i + 1 < argc) {
            filepath = argv[++i];
        } else if ((std::strcmp(argv[i], "-t") == 0 || std::strcmp(argv[i], "--time") == 0) && i + 1 < argc) {
            time_mode = argv[++i];
        } else if ((std::strcmp(argv[i], "-p") == 0 || std::strcmp(argv[i], "--pattern") == 0) && i + 1 < argc) {
            pattern = argv[++i];
        }
    }
    
    if (filepath.empty()) {
        std::cerr << "Error: Log file path is required.\n\n";
        print_usage(argv[0]);
        return 1;
    }
    
    logagg::LogParser parser;
    logagg::Aggregator aggregator;
    
    if (time_mode == "hourly") {
        aggregator.set_time_bucket(logagg::TimeBucket::HOURLY);
    } else if (time_mode == "minute") {
        aggregator.set_time_bucket(logagg::TimeBucket::MINUTE);
    }
    
    if (!pattern.empty()) {
        aggregator.set_pattern(pattern);
    }
    
    try {
        auto entries = parser.parse_file(filepath);
        
        if (entries.empty()) {
            std::cout << "No log entries found in file.\n";
            return 0;
        }
        
        auto result = aggregator.aggregate(entries);
        aggregator.print_results(result);
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}
