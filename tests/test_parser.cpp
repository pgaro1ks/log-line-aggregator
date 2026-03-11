#include <cassert>
#include <iostream>
#include "log_parser.hpp"

using namespace logagg;

void test_empty_line_handling() {
    LogParser parser;
    
    // Test that empty lines don't crash
    auto entry = parser.parseLine("");
    assert(entry.raw_line.empty());
    
    // Test whitespace-only line
    entry = parser.parseLine("   \t  ");
    assert(entry.message.empty() || entry.raw_line == "   \t  ");
    
    std::cout << "test_empty_line_handling PASSED" << std::endl;
}

void test_timestamp_formats() {
    LogParser parser;
    
    // ISO format
    auto entry = parser.parseLine("2024-01-15T10:30:45 ERROR Something failed");
    assert(entry.timestamp == "2024-01-15T10:30:45");
    assert(entry.level == LogLevel::ERROR);
    
    // ISO format with space
    entry = parser.parseLine("2024-01-15 10:30:45 WARN Warning message");
    assert(entry.timestamp == "2024-01-15 10:30:45");
    assert(entry.level == LogLevel::WARN);
    
    // Simple time format
    entry = parser.parseLine("[14:22:33] INFO Application started");
    assert(entry.timestamp == "14:22:33");
    assert(entry.level == LogLevel::INFO);
    
    std::cout << "test_timestamp_formats PASSED" << std::endl;
}

void test_level_detection() {
    LogParser parser;
    
    // Test case insensitivity
    auto entry = parser.parseLine("error: something broke");
    assert(entry.level == LogLevel::ERROR);
    
    entry = parser.parseLine("Error: something broke");
    assert(entry.level == LogLevel::ERROR);
    
    entry = parser.parseLine("ERROR: something broke");
    assert(entry.level == LogLevel::ERROR);
    
    // Test FATAL maps to ERROR
    entry = parser.parseLine("FATAL: critical failure");
    assert(entry.level == LogLevel::ERROR);
    
    // Test unknown level
    entry = parser.parseLine("Just some random text");
    assert(entry.level == LogLevel::UNKNOWN);
    
    std::cout << "test_level_detection PASSED" << std::endl;
}

void test_message_extraction() {
    LogParser parser;
    
    auto entry = parser.parseLine("2024-01-15T10:30:45 ERROR Database connection failed");
    assert(entry.message.find("Database connection failed") != std::string::npos);
    
    std::cout << "test_message_extraction PASSED" << std::endl;
}

int main() {
    std::cout << "Running log parser tests..." << std::endl;
    
    test_empty_line_handling();
    test_timestamp_formats();
    test_level_detection();
    test_message_extraction();
    
    std::cout << "All tests PASSED!" << std::endl;
    return 0;
}
