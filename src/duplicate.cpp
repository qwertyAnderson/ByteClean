#include "duplicate.h"

#include <fstream>
#include <sstream>
#include <unordered_map>
#include <algorithm>
#include <cctype>
#include <functional>

using namespace std;



size_t fileContentHash(const string& filePath, bool& ok)
{
    ok = false;

    ifstream file(filePath, ios::binary);

    if (!file)
    {
        return 0;
    }

    string content{
        istreambuf_iterator<char>(file),
        istreambuf_iterator<char>()
    };

    hash<string> hasher;
    ok = true;

    return hasher(content);
}



static string getBaseName(const string& path)
{
    size_t pos = path.find_last_of("\\/");
    return (pos == string::npos) ? path : path.substr(pos + 1);
}

static string normalizeFilename(string filename)
{
    transform(
        filename.begin(),
        filename.end(),
        filename.begin(),
        ::tolower
    );

    size_t dotPos = filename.find_last_of('.');
    if (dotPos != string::npos)
    {
        filename = filename.substr(0, dotPos);
    }

    string cleaned;

    for (char ch : filename)
    {
        if (ch == '_')
        {
            ch = ' ';
        }

        if (!cleaned.empty() && cleaned.back() == ' ' && ch == ' ')
        {
            continue;
        }

        cleaned += ch;
    }

    while (!cleaned.empty() && cleaned.back() == ' ')
    {
        cleaned.pop_back();
    }

    return cleaned;
}


static string findExactDuplicates(const vector<FileInfo>& files)
{
    ostringstream out;
    unordered_map<long long, vector<FileInfo>> sizeGroups;

    for (const auto& file : files)
    {
        sizeGroups[file.size].push_back(file);
    }

    int count = 0;

    for (auto& group : sizeGroups)
    {
        if (group.second.size() < 2)
        {
            continue;
        }

        unordered_map<size_t, vector<FileInfo>> hashGroups;

        for (const auto& file : group.second)
        {
            bool ok = false;
            size_t hashValue = fileContentHash(file.path, ok);

            if (ok)
            {
                hashGroups[hashValue].push_back(file);
            }
        }

        for (auto& hashGroup : hashGroups)
        {
            if (hashGroup.second.size() < 2)
            {
                continue;
            }

            count++;

            out << "Duplicate Set " << count
                << " (" << hashGroup.second.size() << " files)\n";

            for (const auto& file : hashGroup.second)
            {
                out << "  " << file.path << "\n";
            }

            out << "\n";
        }
    }

    if (count == 0)
    {
        out << "No exact duplicates found.\n";
    }

    return out.str();
}



static string findSimilarNames(const vector<FileInfo>& files)
{
    ostringstream out;
    unordered_map<string, vector<FileInfo>> groups;

    for (const auto& file : files)
    {
        string normalized = normalizeFilename(
            getBaseName(file.path)
        );

        if (!normalized.empty())
        {
            groups[normalized].push_back(file);
        }
    }

    int count = 0;

    for (auto& group : groups)
    {
        if (group.second.size() < 2)
        {
            continue;
        }

        count++;

        out << "Similar Group " << count
            << " (" << group.second.size() << " files)\n";

        for (const auto& file : group.second)
        {
            out << "  " << file.path << "\n";
        }

        out << "\n";
    }

    if (count == 0)
    {
        out << "No similar names found.\n";
    }

    return out.str();
}



string buildDuplicateReport(const vector<FileInfo>& files)
{
    ostringstream out;

    out << "EXACT DUPLICATES\n";
    out << findExactDuplicates(files);
    out << "\n";

    out << "SIMILAR NAMES\n";
    out << findSimilarNames(files);

    return out.str();
}