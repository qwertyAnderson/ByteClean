#include "sort.h"
#include <vector>
#include <string>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <cctype>

using namespace std;

bool naturalCompare(const string& a, const string& b) 
{
    int i = 0, j = 0;

    while (i < a.size() && j < b.size()) 
    {
        if (isdigit(a[i]) && isdigit(b[j])) 
        {
            int num1 = 0;
            int num2 = 0;

            while (i < a.size() && isdigit(a[i])) 
            {
                num1 = num1 * 10 + (a[i] - '0');
                i++;
            }

            while (j < b.size() && isdigit(b[j])) 
            {
                num2 = num2 * 10 + (b[j] - '0');
                j++;
            }

            if (num1 != num2) 
            {
                return num1 < num2;
            }
        } 
        else 
        {
            char c1 = tolower(a[i]);
            char c2 = tolower(b[j]);

            if (c1 != c2) 
            {
                return c1 < c2;
            }

            i++;
            j++;
        }
    }

    return a.size() < b.size();
}

static string formatDate(long long timestamp) 
{
    time_t rawTime = static_cast<time_t>(timestamp);
    tm localTime = {};
    localtime_s(&localTime, &rawTime);

    ostringstream out;
    out << put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

void merge(vector<FileInfo>& files, int left, int middle, int right, const string& field) 
{
    int leftSize = middle - left + 1;
    int rightSize = right - middle;

    vector<FileInfo> leftPart(leftSize);
    vector<FileInfo> rightPart(rightSize);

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

        if (field == "name") 
        {
            shouldTakeLeft = naturalCompare(leftPart[i].name, rightPart[j].name);
        } 
        else if (field == "size") 
        {
            shouldTakeLeft = leftPart[i].size <= rightPart[j].size;
        } 
        else if (field == "date") 
        {
            shouldTakeLeft = leftPart[i].modifiedTime <= rightPart[j].modifiedTime;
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

void mergeSortByField(vector<FileInfo>& files, int left, int right, const string& field) 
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

string sortWithAlgorithm(vector<FileInfo> files, const string& sortType) 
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

    for (const FileInfo& file : files) 
    {
        result += file.name;
        result += " | ";
        result += to_string(file.size);
        result += " | ";
        result += formatDate(file.modifiedTime);
        result += " | ";
        result += file.path;
        result += "\n";
    }

    return result;
}