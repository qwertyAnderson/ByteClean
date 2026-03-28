#include "search.h"
#include <string>
#include <vector>
#include <ctime>
#include <sstream>
#include <iomanip>

using namespace std;

static string formatDate(long long timestamp) 
{
    time_t rawTime = static_cast<time_t>(timestamp);
    tm localTime = {};
    localtime_s(&localTime, &rawTime);

    ostringstream out;
    out << put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

string searchWithAlgorithm(const vector<FileRecord>& files, const string& keyword) 
{
    string result;
    int matchCount = 0;

    for (const FileRecord& file : files) 
    {
        if (file.name.find(keyword) != string::npos) 
        {
            result += file.name;
            result += " | ";
            result += to_string(file.size);
            result += " | ";
            result += file.path;
            result += " | ";
            result += formatDate(file.date);
            result += "\n";
            matchCount++;
        }
    }

    if (matchCount == 0) 
    {
        return "No matching files found.";
    }

    return result;
}
