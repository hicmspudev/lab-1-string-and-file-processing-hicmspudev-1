#ifndef FORMATTING_H
#define FORMATTING_H

#include <string>

// Formatting helpers for the Log File Analyzer lab.
// A "log line" is expected to be:
//   YYYY-MM-DD HH:MM:SS | METHOD | /route/path | STATUS | Nms
// where fields are separated by '|', and whitespace around fields is allowed.

std::string CSVHeader();

// Returns a CSV-formatted line:
//   Timestamp,Method,Route,StatusCode,ResponseTime
// ResponseTime is returned as a number of milliseconds (no "ms" suffix).
//
// Precondition: IsValidLogLine(logLine) == true
std::string FormatAsCSV(const std::string& logLine);

// Returns the response time in milliseconds.
//
// Precondition: IsValidLogLine(logLine) == true
int GetResponseTimeMs(const std::string& logLine);

// Returns the route (e.g., "/api/users").
//
// Precondition: IsValidLogLine(logLine) == true
std::string GetRoute(const std::string& logLine);

// Validates whether the line matches the expected format.
bool IsValidLogLine(const std::string& logLine);

#endif // FORMATTING_H
