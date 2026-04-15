[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/c6TpxKSu)
# Log File Analyzer

## Goal

Your assignment is to write a C++ program that reads a server log file and writes it out to a CSV file.

In addition, your program will compute statistics about the log entries:

- Minimum response time
- Maximum response time
- Average response time
- Number of 4xx errors
- Number of 5xx errors

As an **extra credit**, your program will determine the most frequent route in the log file.

---

## What Is a Log File?

A log file is a plain text file where each line represents one HTTP request handled by a server.

Each line in the input file will follow this format:

    Timestamp | Method | Route | StatusCode | ResponseTime

Example:

    2026-02-27 18:42:01 | GET | /api/users | 200 | 123ms

---

## Field Description

| Field        | Description                                                                                         |
|--------------|-----------------------------------------------------------------------------------------------------|
| Timestamp    | Date and time of the request                                                                        |
| Method       | [HTTP method (GET, POST, etc.)](https://gist.github.com/ross-u/95edf274b378711e2115239ab64abd7b)                                                                   |
| Route        | The URL path                                                                                        |
| StatusCode   | [HTTP response code](https://www.oxitsolutions.co.uk/blog/http-status-code-cheat-sheet-infographic) |
| ResponseTime | Response time in milliseconds (ends in `ms`)                                                        |

---

## Important Notes

- Fields are separated by the character `|`
- Whitespace may (or may not) appear around the separators
- Response time always ends in `ms`
- Some lines may be malformed
- You **must not assume** that every line is valid

Your program must:

- Validate each line before processing
- Skip malformed lines without crashing
- Continue processing remaining lines

---

## What Is a CSV File?

A CSV (Comma-Separated Values) file stores data with commas separating values.

The first line of your output file must be:

    Timestamp,Method,Route,StatusCode,ResponseTime

Example output line:

    2026-02-27 18:42:01,GET,/api/users,200,123

Notes:

- The `ms` suffix must be removed.
- There should be no extra spaces in the CSV output.
- Output formatting must match exactly.

---

## A Sample Run

    VALIDATION SUCCEEDS
    Input Log File Name: sample.log
    Output File Name: output.csv
    Minimum response time: 89
    Maximum response time: 301
    Average response time: 167.6
    4xx errors: 1
    5xx errors: 1
    Input Log File Name:

Program behavior:

1. The program first runs unit tests.
2. If validation succeeds, it enters a loop.
3. The user is prompted for a log file name.
4. Special cases:
    - If a blank line is entered → program terminates.
    - If the file cannot be opened → print error and restart loop.
5. If input file opens successfully:
    - Prompt for output file name.
    - If output file cannot be opened → print error and restart loop.
6. Process file.
7. Display statistics.
8. Loop again.

---

## Repo Layout

The supplied repository contains:

### 1) `main.cpp`

This file launches the interactive program.  
**Do not modify this file.**

---

### 2) `main_tests.cpp`

This file runs unit tests to validate your formatting logic.  
**Do not modify this file.**

---

### 3) `LogProcessing.h`

Declares:

    void ProcessFiles();

**Do not modify this file.**

---

### 4) `LogProcessing.cpp`

This file contains all file handling logic:

- Prompting for file names
- Opening and closing files
- Reading lines
- Writing CSV lines
- Computing statistics
- Printing error messages

You must implement this file.

It would be poor style to put all logic inside one function.  
Break your logic into meaningful helper functions.

---

### 5) `Formatting.h`

Declares:

    std::string CSVHeader();
    std::string FormatAsCSV(const std::string& logLine);
    int GetResponseTimeMs(const std::string& logLine);
    std::string GetRoute(const std::string& logLine);
    bool IsValidLogLine(const std::string& logLine);

You may adjust parameter declarations appropriately (for example, using `const` references).

No other modifications should be made.

---

### 6) `Formatting.cpp`

This file contains the implementation of all parsing and formatting logic.

Good style requires you to define helper functions.

---

### 7) `CMakeLists.txt`

Used by CLion to build the project.  

---

## What Is Expected

Your code:

- **Must compile**
- **Must not compile with warnings**
- **Must not crash**
- Must follow good programming practices
- Must match output format exactly

---

## Required Header Comment

Every source file must contain:

```c++
/**
 * @file name-of-file.cpp
 * @brief <State your purpose here>
 *
 * @details
 * Lab 1: String and File Review
 * CSC 2430 - Spring 1667
 *
 * @author Rocky Balboa
 */
```

---

## Good Programming Practices

Your code should demonstrate:

- Proper indentation
- Meaningful variable names
- CamelCase for functions
- camelCase for variables
- SNAKE_CASE for constants
- Appropriate comments
- Logical function decomposition
- No duplicated logic
- Const correctness

Failure to follow good practices will result in point deductions.

---

## Grading

| Item                                             | Points |
|--------------------------------------------------|-------:|
| Unit Tests Pass (VALIDATION SUCCEEDS)           |     60 |
| File Reading (opens file)                       |      5 |
| Handles File Not Found                          |      5 |
| Skips malformed lines safely                    |     10 |
| Calculates min, max, avg correctly              |     25 |
| Counts 4xx and 5xx correctly                    |      5 |
| Loops properly                                  |      5 |
| Stops on blank input                            |      5 |

---

## Deductions

- −2 per good-practice violation
- −10 if program crashes
- −5 if header comments missing
- −5 if insufficient comments
- −5 per ignored instruction

---

## Extra Credit (+10 Points)

Determine the most frequent route in the log file and display:

    Most frequent route: /api/users (5)

Requirements:

- Must be computed correctly
- Must work with any valid input file
- Must not break base functionality

---

## How to Build and Run

Run your program from within CLion, if you use `main.cpp` running it would look like this:
```bash
Input Log File Name: sample.csv
ERROR: sample.csv not found
Input Log File Name: sample.log
Output File Name: sample.csv
Processed 5 valid lines.
Skipped 0 invalid lines.
Minimum response time (ms): 40
Maximum response time (ms): 301
Average response time (ms): 122.6
4xx errors: 1
5xx errors: 1
Input Log File Name:
```

The program should stop when you just prest the "enter" key.

If you run your program using `main_test.cpp` then the output would be like this:
```bash
TEST PASSED (CSV header                                          ) Total Passed: 1
TEST PASSED (Valid line parses correctly                         ) Total Passed: 2
TEST PASSED (Whitespace robustness                               ) Total Passed: 3
TEST PASSED (Invalid timestamp rejected                          ) Total Passed: 4
TEST PASSED (Invalid method rejected                             ) Total Passed: 5
TEST PASSED (Invalid status rejected                             ) Total Passed: 6
TEST PASSED (Invalid response time rejected                      ) Total Passed: 7
TEST PASSED (Missing field rejected                              ) Total Passed: 8
TEST PASSED (Read 10 lines and try all operations                ) Total Passed: 9
VALIDATION SUCCEEDS

Process finished with exit code 0
```
> Note: We will mainly use the unit tests to grade your assignment.

### How to change which main to use?

If you want to use `main.cpp` make sure the file `CMakeLists.txt` looks like this:
```cmake
cmake_minimum_required(VERSION 4.1)
project(log_analyzer_solution)

set(CMAKE_CXX_STANDARD 20)

add_executable(log_analyzer_solution
        main.cpp
        Formatting.cpp
        Formatting.h
        LogProcessing.cpp
        LogProcessing.h
)

```

If you want to use `main_test.cpp`, to run the tests make sure the file `CMakeLists.txt` looks like this:
```cmake
cmake_minimum_required(VERSION 4.1)
project(log_analyzer_solution)

set(CMAKE_CXX_STANDARD 20)

add_executable(log_analyzer_solution
        main_tests.cpp
        Formatting.cpp
        Formatting.h
        LogProcessing.cpp
        LogProcessing.h
)

```




---

## Final Notes

You are responsible for:

- Handling malformed input safely
- Writing clean and maintainable code
- Matching output format exactly

Test your program thoroughly.

You can autograde your own assignment using the unit tests that are in `main_test.cpp`
