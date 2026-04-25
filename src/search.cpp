#include "search.h"

#include <sstream>
#include <iomanip>
#include <ctime>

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


static bool matchesKeyword(
    const FileInfo& file,
    const string& keyword)
{
    return file.name.find(keyword) != string::npos;
}

static void appendFileInfo(
    ostringstream& out,
    const FileInfo& file)
{
    out << file.name
        << " | "
        << file.size
        << " | "
        << formatDate(file.modifiedTime)
        << " | "
        << file.path
        << "\n";
}


string searchWithAlgorithm(
    const vector<FileInfo>& files,
    const string& keyword)
{
    ostringstream result;
    int matchCount = 0;

    for (const auto& file : files)
    {
        if (!matchesKeyword(file, keyword))
        {
            continue;
        }

        appendFileInfo(result, file);
        matchCount++;
    }

    if (matchCount == 0)
    {
        return "No matching files found.";
    }

    return result.str();
}