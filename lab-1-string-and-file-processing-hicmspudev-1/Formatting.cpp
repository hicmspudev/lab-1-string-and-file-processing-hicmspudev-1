/**
 * @file Formatting.cpp
 * @brief Parses log lines and converts them into CSV format.
 *
 * Lab 1: String and File Review
 * CSC 2430 - Spring 1667
 *
 * @author Ivan Cabrera Maldonado
 */

#include "Formatting.h"
#include <string>
#include <vector>

using namespace std;

// removes spaces around a string
string Trim(const string& s)
{
    int start = 0;
    int end = s.length() - 1;

    while (start <= end && (s[start] == ' ' || s[start] == '\t'))
        start++;

    while (end >= start && (s[end] == ' ' || s[end] == '\t'))
        end--;

    return s.substr(start, end - start + 1);
}

// splits using '|'
vector<string> Split(const string& line)
{
    vector<string> parts;

    int start = 0;
    int pos = line.find('|');

    while (pos != string::npos)
    {
        parts.push_back(Trim(line.substr(start, pos - start)));
        start = pos + 1;
        pos = line.find('|', start);
    }

    parts.push_back(Trim(line.substr(start)));

    return parts;
}

// checks if string is only numbers
bool IsNumber(const string& s)
{
    if (s.length() == 0)
        return false;

    for (int i = 0; i < s.length(); i++)
    {
        if (s[i] < '0' || s[i] > '9')
            return false;
    }

    return true;
}

string CSVHeader()
{
    return "Timestamp,Method,Route,StatusCode,ResponseTime";
}

bool IsValidLogLine(const string& logLine)
{
    vector<string> parts = Split(logLine);

    if (parts.size() != 5)
        return false;

    string status = parts[3];
    string response = parts[4];

    if (response.length() < 3)
        return false;

    if (response.substr(response.length() - 2) != "ms")
        return false;

    string numberPart = response.substr(0, response.length() - 2);

    if (!IsNumber(numberPart))
        return false;

    if (!IsNumber(status))
        return false;

    return true;
}

int GetResponseTimeMs(const string& logLine)
{
    vector<string> parts = Split(logLine);

    if (parts.size() != 5)
        return -1;

    string response = parts[4];

    if (response.length() < 3)
        return -1;

    string numberPart = response.substr(0, response.length() - 2);

    if (!IsNumber(numberPart))
        return -1;

    return stoi(numberPart);
}

string GetRoute(const string& logLine)
{
    vector<string> parts = Split(logLine);

    if (parts.size() != 5)
        return "";

    return parts[2];
}

string FormatAsCSV(const string& logLine)
{
    if (!IsValidLogLine(logLine))
        return "";

    vector<string> parts = Split(logLine);

    string timestamp = parts[0];
    string method = parts[1];
    string route = parts[2];
    string status = parts[3];
    string response = parts[4];

    string numberPart = response.substr(0, response.length() - 2);

    return timestamp + "," + method + "," + route + "," + status + "," + numberPart;
}

