# log-line-aggregator

A command-line tool that aggregates and summarizes log file entries by timestamp, severity level, or custom regex patterns, making it easier to spot patterns and anomalies in large log files.

## Features

- Group log entries by severity level (ERROR, WARN, INFO, DEBUG) with occurrence counts
- Time-based bucketing showing log distribution across hourly or minute intervals
- Pattern matching to aggregate similar messages using configurable regex filters

## Building

### Prerequisites

- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.14 or higher

### Build Instructions

```bash
mkdir build && cd build
cmake ..
make
```

Or using Make directly:

```bash
make
```

## Usage

```bash
# Basic usage - aggregate by severity level
./log-line-aggregator -f /var/log/app.log

# Time-based bucketing (hourly)
./log-line-aggregator -f /var/log/app.log -t hourly

# Time-based bucketing (by minute)
./log-line-aggregator -f /var/log/app.log -t minute

# Custom pattern matching
./log-line-aggregator -f /var/log/app.log -p "Connection.*timeout"

# Combine options
./log-line-aggregator -f /var/log/app.log -t hourly -p "ERROR.*database"
```

### Options

| Option | Description |
|--------|-------------|
| `-f, --file <path>` | Input log file path (required) |
| `-t, --time <mode>` | Time bucketing: `hourly` or `minute` |
| `-p, --pattern <regex>` | Custom regex pattern to filter/group |
| `-h, --help` | Show help message |

### Example Output

```
=== Log Level Summary ===
ERROR:  42 entries
WARN:  156 entries
INFO:  1203 entries
DEBUG:  89 entries

=== Hourly Distribution ===
2024-01-15 08:00 - 234 entries
2024-01-15 09:00 - 456 entries
2024-01-15 10:00 - 312 entries
```

## License

MIT License
