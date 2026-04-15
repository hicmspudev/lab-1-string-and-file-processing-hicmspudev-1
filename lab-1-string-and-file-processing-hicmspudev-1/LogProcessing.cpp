/**
 * @file LogProcessing.cpp
 * @brief Handles file input/output and computes log statistics.
 *
 * Lab 1: String and File Review
 * CSC 2430 - Spring 1667
 *
 * @author Ivan Cabrera Maldonado
 */

#include "LogProcessing.h"
#include "Formatting.h"

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// split line using '|'
vector<string> SplitLocal(const string& line)
{
    vector<string> parts;

    int start = 0;
    int pos = line.find('|');

    while (pos != string::npos)
    {
        parts.push_back(line.substr(start, pos - start));
        start = pos + 1;
        pos = line.find('|', start);
    }

    parts.push_back(line.substr(start));
    return parts;
}

// check if string is number
bool IsNumberLocal(const string& s)
{
    if (s.length() == 0)
        return false;

    for (int i = 0; i < (int)s.length(); i++)
    {
        if (s[i] < '0' || s[i] > '9')
            return false;
    }

    return true;
}

// extract status code safely
int GetStatus(const string& line)
{
    vector<string> parts = SplitLocal(line);

    if (parts.size() != 5)
        return -1;

    string status = parts[3];

    if (!IsNumberLocal(status))
        return -1;

    return stoi(status);
}

void ProcessFiles()
{
    string inputFileName;
    string outputFileName;
    string line;

    while (true)
    {
        cout << "Input Log File Name: ";
        getline(cin, inputFileName);

        if (inputFileName == "")
            return;

        ifstream inFile(inputFileName);

        if (!inFile.is_open())
        {
            cout << "ERROR: " << inputFileName << " not found" << endl;
            continue;
        }

        cout << "Output File Name: ";
        getline(cin, outputFileName);

        ofstream outFile(outputFileName);

        if (!outFile.is_open())
        {
            cout << "ERROR: " << outputFileName << " cannot be opened" << endl;
            continue;
        }

        outFile << CSVHeader() << endl;

        int minTime = 1000000000;
        int maxTime = 0;
        double totalTime = 0;
        int count = 0;

        int count4xx = 0;
        int count5xx = 0;
        int skipped = 0;

        while (getline(inFile, line))
        {
            if (IsValidLogLine(line))
            {
                outFile << FormatAsCSV(line) << endl;

                int time = GetResponseTimeMs(line);

                if (time < minTime)
                    minTime = time;

                if (time > maxTime)
                    maxTime = time;

                totalTime += time;
                count++;

                int status = GetStatus(line);

                if (status >= 400 && status < 500)
                    count4xx++;

                if (status >= 500 && status < 600)
                    count5xx++;
            }
            else
            {
                skipped++;
            }
        }

        inFile.close();
        outFile.close();

        double avg = 0;
        if (count > 0)
            avg = totalTime / count;

        cout << "Processed " << count << " valid lines." << endl;
        cout << "Skipped " << skipped << " invalid lines." << endl;
        cout << "Minimum response time (ms): " << minTime << endl;
        cout << "Maximum response time (ms): " << maxTime << endl;
        cout << "Average response time (ms): " << avg << endl;
        cout << "4xx errors: " << count4xx << endl;
        cout << "5xx errors: " << count5xx << endl;
    }
}