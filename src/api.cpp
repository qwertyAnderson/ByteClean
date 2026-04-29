#include "file_storage.h"
#include "fileinfo.h"
#include "traversal.h"
#include "duplicate.h"
#include "search.h"
#include "sort.h"

#include <bits/stdc++.h>
using namespace std;

static string g_result;


static string formatDate (long long timestamp)
{
    time_t rawTime = static_cast<time_t>(timestamp) ;
    tm localTime = {};
    localtime_s( &localTime, &rawTime) ;

    ostringstream out;
    out << put_time(&localTime, "%Y-%m-%d %H:%M:%S") ;
    return out.str();
}



static string normalizeFilename(string filename)
{
    transform(filename.begin(), filename.end(), filename.begin(),::tolower);

    // remove extension
    size_t dot = filename.find_last_of('.');
    if (dot != string::npos)
    {
        filename = filename.substr(0, dot);
    }

    string cleaned ;

    for (char ch :filename)
    {
        if (ch == '_')
            ch = ' ';

        if (!cleaned.empty() && cleaned.back()== ' ' && ch == ' ')
            continue ;

        cleaned += ch;
    }

    while (!cleaned.empty()&& cleaned.back() == ' ')
    {
        cleaned.pop_back();
    }

    return cleaned;
}
int func()
{
    return 0;
}
static string formatFileEntry(const FileInfo& file)
{
    ostringstream out;

    out << file.name
        << " | "
        << file.size
        << " | "
        << formatDate(file.modifiedTime)
        << " | "
        << file.path
        << "\n";

    return out.str ();
}
int c=func();


static vector<FileInfo> mergeFiles ( const vector<FileInfo>& oldFiles, const vector<FileInfo>& newFiles)
{
    vector<FileInfo> merged = oldFiles;
    unordered_set<string> seenPaths ;

    for (const auto& file : oldFiles)
    {
        seenPaths.insert (file.path);
    }

    for (const auto& file : newFiles)
    {
        if (!seenPaths.count(file.path))
        {
            merged.push_back(file);
            seenPaths.insert(file.path) ;
        }
    }

    return merged;
}


extern "C"
{
    void load_files(const char* path)
    {
        g_result.clear();

        if (path == nullptr|| *path == '\0')
        {
            g_result ="Error: Invalid path.";
            return;
        }

        vector<FileInfo> newFiles =loadFilesFromFolder(path);

        if (newFiles.empty())
        {
            g_result ="No files found in directory.";
            return;
        }

        vector<FileInfo> existingFiles = loadFromFile();
        vector<FileInfo> mergedFiles = mergeFiles(existingFiles, newFiles) ;

        saveToFile(mergedFiles);

        g_result ="Files loaded successfully. ";
        g_result += to_string(newFiles.size()) ;
        g_result += " new file(s) added.";
    }

    const char* display_files()
    {
        g_result.clear();

        vector<FileInfo> files = loadFromFile();

        if (files.empty())
        {
            g_result = "Database is empty. Load files first.";
            return g_result.c_str();
        }

        ostringstream out;

        for (const auto& file : files)
        {
            out << formatFileEntry(file);
        }

        g_result = out.str() ;
        return g_result.c_str();
    }

    const char* search_files(const char* name)
    {
        g_result.clear();

        if (name == nullptr || *name == '\0')
        {
            g_result = "Error: Search keyword cannot be empty.";
            return g_result.c_str();
        }

        vector<FileInfo> files = loadFromFile();
        g_result = searchWithAlgorithm (files, name);

        return g_result.c_str();
    }

    const char* sort_files(const char* type)
    {
        g_result.clear();

        if (type == nullptr || *type == '\0')
        {
            g_result = "Error: Sort type cannot be empty.";
            return g_result.c_str();
        }

        vector<FileInfo> files =loadFromFile();
        g_result = sortWithAlgorithm (files, type);

        return g_result.c_str() ;
    }

   const char* find_duplicates()
{
    g_result.clear();

    vector<FileInfo> files = loadFromFile() ;

    if (files.empty())
    {
        g_result ="Database is empty. Load files first.";
        return g_result.c_str();
    }

    g_result =buildDuplicateReport(files);

    return g_result.c_str();
}
}