// Title: Log File Analyzer - main_tests.cpp
//
// Purpose: Unit tests for core formatting/parsing functions.
//
// Class: CSC 2430
// Author: (solution)
// The following code is from my authorship with the exception of the
// code provided by the instructors of this course.

#include "Formatting.h"

#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <string>
#include <vector>

namespace {

constexpr int kDescWidth = 52; // matches the style in the example output

bool HasFlag(int argc, char** argv, const std::string& flag) {
    for (int i = 1; i < argc; ++i) {
        if (argv[i] == flag) {
            return true;
        }
    }
    return false;
}

void Report(bool passed,
            const std::string& description,
            int& totalPassed,
            bool gradeOnly) {
    if (passed) {
        ++totalPassed;
    }

    if (gradeOnly) {
        return;
    }

    std::cout << (passed ? "TEST PASSED" : "TEST FAILED")
              << " (" << std::left << std::setw(kDescWidth) << description << ") "
              << "Total Passed: " << totalPassed
              << std::endl;
}

bool TestCSVHeader() {
    return CSVHeader() == "Timestamp,Method,Route,StatusCode,ResponseTime";
}

bool TestValidLineParsesCorrectly() {
    const std::string line = "2026-02-27 18:42:01 | GET | /api/users | 200 | 123ms";
    return IsValidLogLine(line)
        && GetResponseTimeMs(line) == 123
        && GetRoute(line) == "/api/users"
        && FormatAsCSV(line) == "2026-02-27 18:42:01,GET,/api/users,200,123";
}

bool TestWhitespaceRobustness() {
    const std::string line = "2026-02-27 18:42:01|GET |/api/users|200|123ms";
    return IsValidLogLine(line)
        && FormatAsCSV(line) == "2026-02-27 18:42:01,GET,/api/users,200,123";
}

bool TestInvalidTimestampRejected() {
    const std::string line = "2026/02/27 18:42:01 | GET | /api/users | 200 | 123ms";
    return !IsValidLogLine(line);
}

bool TestInvalidMethodRejected() {
    const std::string line = "2026-02-27 18:42:01 | Get | /api/users | 200 | 123ms";
    return !IsValidLogLine(line);
}

bool TestInvalidStatusRejected() {
    const std::string line = "2026-02-27 18:42:01 | GET | /api/users | 999 | 123ms";
    return !IsValidLogLine(line);
}

bool TestInvalidResponseTimeRejected() {
    const std::string line = "2026-02-27 18:42:01 | GET | /api/users | 200 | 12s";
    return !IsValidLogLine(line);
}

bool TestMissingFieldRejected() {
    const std::string line = "2026-02-27 18:42:01 | GET | /api/users | 200";
    return !IsValidLogLine(line);
}

bool TestRead10LinesAndTryAllOperations() {
    // Create a deterministic 10-line log file.
    const std::string filename = "ten_lines_test.log";
    {
        std::ofstream out(filename);
        if (!out) {
            return false;
        }
        out << "2026-02-27 18:42:01 | GET  | /api/users   | 200 | 123ms\n";
        out << "2026-02-27 18:42:03 | POST | /login      | 401 | 89ms\n";
        out << "2026-02-27 18:42:05 | GET  | /dashboard  | 500 | 301ms\n";
        out << "2026-02-27 18:42:06 | GET  | /api/users  | 200 | 40ms\n";
        out << "2026-02-27 18:42:07 | GET  | /api/users  | 200 | 60ms\n";
        out << "2026-02-27 18:42:08 | GET  | /api/orders | 200 | 150ms\n";
        out << "2026-02-27 18:42:09 | GET  | /api/orders | 503 | 210ms\n";
        out << "2026-02-27 18:42:10 | GET  | /login      | 200 | 70ms\n";
        out << "2026-02-27 18:42:11 | GET  | /api/users  | 404 | 55ms\n";
        out << "2026-02-27 18:42:12 | GET  | /api/users  | 200 | 95ms\n";
    }

    std::ifstream in(filename);
    if (!in) {
        return false;
    }

    int validLines = 0;
    int minMs = 0;
    int maxMs = 0;
    long long sumMs = 0;
    int count4xx = 0;
    int count5xx = 0;
    std::map<std::string, int> routeCounts;

    std::string line;
    while (std::getline(in, line)) {
        // Operation 1: validate
        if (!IsValidLogLine(line)) {
            return false;
        }

        // Operation 2: parse time
        const int ms = GetResponseTimeMs(line);

        // Operation 3: parse route
        const std::string route = GetRoute(line);

        // Operation 4: format CSV
        const std::string csv = FormatAsCSV(line);

        // Spot-check CSV shape: it should have exactly 4 commas.
        int commas = 0;
        for (char c : csv) {
            if (c == ',') {
                ++commas;
            }
        }
        if (commas != 4) {
            return false;
        }

        if (validLines == 0) {
            minMs = maxMs = ms;
        } else {
            if (ms < minMs) {
                minMs = ms;
            }
            if (ms > maxMs) {
                maxMs = ms;
            }
        }
        sumMs += ms;
        ++validLines;

        // Extract status from CSV (Timestamp,Method,Route,StatusCode,ResponseTime)
        std::vector<std::string> fields;
        std::string current;
        for (char c : csv) {
            if (c == ',') {
                fields.push_back(current);
                current.clear();
            } else {
                current.push_back(c);
            }
        }
        fields.push_back(current);
        if (fields.size() != 5) {
            return false;
        }

        const int status = std::stoi(fields[3]);
        if (status >= 400 && status <= 499) {
            ++count4xx;
        }
        if (status >= 500 && status <= 599) {
            ++count5xx;
        }
        ++routeCounts[route];
    }

    if (validLines != 10) {
        return false;
    }
    if (minMs != 40 || maxMs != 301) {
        return false;
    }

    const double avg = static_cast<double>(sumMs) / static_cast<double>(validLines);
    if (std::fabs(avg - 119.3) > 1e-9) {
        return false;
    }
    if (count4xx != 2 || count5xx != 2) {
        return false;
    }

    // Most frequent route is /api/users (5 occurrences).
    std::string mostRoute;
    int mostCount = -1;
    for (const auto& kv : routeCounts) {
        if (kv.second > mostCount) {
            mostCount = kv.second;
            mostRoute = kv.first;
        }
    }
    return mostRoute == "/api/users" && mostCount == 5;
}

} // namespace

int main(int argc, char** argv) {
    const bool gradeOnly = HasFlag(argc, argv, "-grade");

    int totalPassed = 0;
    int totalTests = 0;

    auto run = [&](const std::string& desc, bool (*fn)()) {
        ++totalTests;
        Report(fn(), desc, totalPassed, gradeOnly);
    };

    run("CSV header", &TestCSVHeader);
    run("Valid line parses correctly", &TestValidLineParsesCorrectly);
    run("Whitespace robustness", &TestWhitespaceRobustness);
    run("Invalid timestamp rejected", &TestInvalidTimestampRejected);
    run("Invalid method rejected", &TestInvalidMethodRejected);
    run("Invalid status rejected", &TestInvalidStatusRejected);
    run("Invalid response time rejected", &TestInvalidResponseTimeRejected);
    run("Missing field rejected", &TestMissingFieldRejected);
    run("Read 10 lines and try all operations", &TestRead10LinesAndTryAllOperations);

    auto extraCredit = 0;
#ifdef ENABLE_EXTRA_CREDIT

    int extraPassed = 0;

    if (!gradeOnly) std::cout << "\n--- EXTRA CREDIT TESTS ---\n";

    {
        // Build frequency map manually from known test lines
        std::vector<std::string> lines = {
            "2026-02-27 18:42:01 | GET | /api/users | 200 | 100ms",
            "2026-02-27 18:42:02 | GET | /api/users | 200 | 110ms",
            "2026-02-27 18:42:03 | GET | /dashboard | 200 | 120ms",
            "2026-02-27 18:42:04 | POST | /login | 401 | 130ms",
            "2026-02-27 18:42:05 | GET | /api/users | 200 | 140ms"
        };

        std::map<std::string,int> freq;

        for (const auto& line : lines) {
            if (IsValidLogLine(line)) {
                freq[GetRoute(line)]++;
            }
        }

        std::string mostRoute;
        int maxCount = 0;

        for (const auto& pair : freq) {
            if (pair.second > maxCount) {
                maxCount = pair.second;
                mostRoute = pair.first;
            }
        }
        if (mostRoute == "/api/users" && maxCount == 3) {
            extraPassed++;
            if (!gradeOnly) std::cout << "EXTRA TEST PASSED (Most frequent route logic)\n";
            extraCredit = 1;
        } else {
            if (!gradeOnly) std::cout << "EXTRA TEST FAILED (Most frequent route logic)\n";
        }
        if (!gradeOnly) std::cout << "Extra Credit Tests Passed: " << extraPassed << "\n";
    }


#endif


    if (gradeOnly) {
        std::cout << totalPassed << std::endl;
        std::cout << extraCredit << std::endl;
        return (totalPassed == totalTests) ? 0 : 1;
    }

    if (totalPassed == totalTests) {
        std::cout << "VALIDATION SUCCEEDS" << std::endl;
        return 0;
    }

    std::cout << "VALIDATION FAILS" << std::endl;
    return 1;
}
