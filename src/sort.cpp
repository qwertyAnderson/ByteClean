#include "sort.h"
#include <vector>
#include <string>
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

void merge(vector<FileRecord>& files, int left, int middle, int right, const string& field) 
{
    int leftSize = middle - left + 1;
    int rightSize = right - middle;

    vector<FileRecord> leftPart(leftSize);
    vector<FileRecord> rightPart(rightSize);

    for (int i = 0; i < leftSize; i++) 
    {
        leftPart[i] = files[left + i];
    }

    for (int j = 0; j < rightSize; j++) 
    {
        rightPart[j] = files[middle + 1 + j];
    }

    int i = 0, j = 0, k = left;

    while (i < leftSize && j < rightSize) 
    {
        bool shouldTakeLeft = false;

        if (field == "name") {
            shouldTakeLeft = leftPart[i].name <= rightPart[j].name;
        } else if (field == "size") {
            shouldTakeLeft = leftPart[i].size <= rightPart[j].size;
        } else if (field == "date") {
            shouldTakeLeft = leftPart[i].date <= rightPart[j].date;
        }

        if (shouldTakeLeft) 
        {
            files[k] = leftPart[i];
            i++;
        } 
        else 
        {
            files[k] = rightPart[j];
            j++;
        }
        k++;
    }

    while (i < leftSize) 
    {
        files[k] = leftPart[i];
        i++;
        k++;
    }

    while (j < rightSize) 
    {
        files[k] = rightPart[j];
        j++;
        k++;
    }
}

void mergeSortByField(vector<FileRecord>& files, int left, int right, const string& field) 
{
    if (left >= right) 
    {
        return;
    }

    int middle = left + (right - left) / 2;
    mergeSortByField(files, left, middle, field);
    mergeSortByField(files, middle + 1, right, field);
    merge(files, left, middle, right, field);
}

string sortWithAlgorithm(vector<FileRecord> files, const string& sortType) 
{
    if (files.empty()) 
    {
        return "Database is empty. Load files first.";
    }

    string field;
    if (sortType == "name") 
    {
        field = "name";
    } 
    else if (sortType == "size") 
    {
        field = "size";
    } 
    else if (sortType == "date") 
    {
        field = "date";
    } 
    else 
    {
        return "Invalid sort type. Use: size, name, or date.";
    }

    mergeSortByField(files, 0, files.size() - 1, field);

    string result;
    for (const FileRecord& file : files) 
    {
        result += file.name;
        result += " | ";
        result += to_string(file.size);
        result += " | ";
        result += file.path;
        result += " | ";
        result += formatDate(file.date);
        result += "\n";
    }

    return result;
}
