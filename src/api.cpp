#include "file_storage.h"
#include "fileinfo.h"
#include "traversal.h"
#include "duplicate.h"
#include "search.h"
#include "sort.h"
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <cctype>

using namespace std;

static string g_result;

static string formatDate(long long timestamp) 
{
    time_t rawTime = static_cast<time_t>(timestamp);
    tm localTime = {};
    localtime_s(&localTime, &rawTime);

    ostringstream out;
    out << put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

static vector<FileInfo> mergeFiles(const vector<FileInfo>& existing, const vector<FileInfo>& newFiles) 
{
    vector<FileInfo> result = existing;
    unordered_set<string> existingPaths;

    for (const FileInfo& file : existing) 
    {
        existingPaths.insert(file.path);
    }

    for (const FileInfo& file : newFiles) 
    {
        if (existingPaths.find(file.path) == existingPaths.end()) 
        {
            result.push_back(file);
            existingPaths.insert(file.path);
        }
    }

    return result;
}

extern "C" 
{
    void load_files(const char* path) 
    {
        g_result = "";
        
        if (path == nullptr || path[0] == '\0') 
        {
            g_result = "Error: Invalid path.";
            return;
        }

        // Traverse folder and collect files
        vector<FileInfo> newFiles = loadFilesFromFolder(path);
        if (newFiles.empty()) 
        {
            g_result = "No files found in directory.";
            return;
        }

        // Load existing files from files.txt
        vector<FileInfo> existing = loadFromFile();
        
        //Merge
        vector<FileInfo> merged = mergeFiles(existing, newFiles);

        //Save to files.txt
        saveToFile(merged);
        g_result = "Files loaded successfully. " + to_string(newFiles.size()) + " new file(s) added.";
    }

    const char* display_files() 
    {
        g_result = "";
        vector<FileInfo> files = loadFromFile();

        if (files.empty()) 
        {
            g_result = "Database is empty. Load files first.";
            return g_result.c_str();
        }

        for (const FileInfo& file : files) 
        {
            g_result += file.name;
            g_result += " | ";
            g_result += to_string(file.size);
            g_result += " | ";
            g_result += formatDate(file.modifiedTime);
            g_result += " | ";
            g_result += file.path;
            g_result += "\n";
        }

        return g_result.c_str();
    }

    const char* search_files(const char* name) 
    {
        g_result = "";
        
        if (name == nullptr || name[0] == '\0') 
        {
            g_result = "Error: Search keyword cannot be empty.";
            return g_result.c_str();
        }

        vector<FileInfo> files = loadFromFile();
        g_result = searchWithAlgorithm(files, name);
        return g_result.c_str();
    }

    const char* sort_files(const char* type) 
    {
        g_result = "";
        
        if (type == nullptr || type[0] == '\0') 
        {
            g_result = "Error: Sort type cannot be empty.";
            return g_result.c_str();
        }

        vector<FileInfo> files = loadFromFile();
        g_result = sortWithAlgorithm(files, type);
        return g_result.c_str();
    }
    // Helper function to extract base filename from path
    static string getBaseName(const string& path)
    {
        size_t lastSlash = path.find_last_of("\\/");
        return (lastSlash != string::npos) ? path.substr(lastSlash + 1) : path;
    }

    // Helper function to normalize filename for similarity matching
    static string normalizeFilename(const string& filename)
    {
        // Start with lowercase
        string normalized = filename;
        for (auto& c : normalized)
        {
            c = tolower(c);
        }

        // Remove file extension
        size_t dotPos = normalized.find_last_of('.');
        if (dotPos != string::npos && dotPos > 0)
        {
            normalized = normalized.substr(0, dotPos);
        }

        // Remove (number) patterns like (1), (2), (10), etc.
        string result;
        bool inParens = false;
        for (size_t i = 0; i < normalized.length(); ++i)
        {
            if (normalized[i] == '(')
            {
                // Check if this is a number pattern
                size_t j = i + 1;
                bool isNumber = true;
                while (j < normalized.length() && normalized[j] != ')')
                {
                    if (!isdigit(normalized[j]))
                    {
                        isNumber = false;
                        break;
                    }
                    j++;
                }
                if (isNumber && j < normalized.length() && normalized[j] == ')')
                {
                    // Skip the (number) pattern
                    i = j;
                    inParens = true;
                    continue;
                }
            }

            // Replace underscores and extra spaces with single space
            if (normalized[i] == '_' || normalized[i] == ' ')
            {
                if (result.empty() || result.back() != ' ')
                {
                    result += ' ';
                }
            }
            else
            {
                result += normalized[i];
            }
        }

        // Trim trailing spaces
        while (!result.empty() && result.back() == ' ')
        {
            result.pop_back();
        }

        return result;
    }

    const char* find_duplicates()
    {
        g_result = "";

        vector<FileInfo> files = loadFromFile();

        if (files.empty())
        {
            g_result = "Database is empty. Load files first.";
            return g_result.c_str();
        }

        //  EXACT DUPLICATES 
        g_result += " EXACT DUPLICATES \n";

        // Group by file size
        unordered_map<long long, vector<FileInfo>> sizeGroups;

        for (const FileInfo& file : files)
        {
            sizeGroups[file.size].push_back(file);
        }

        int exactGroupCount = 0;

        // For each size group, compute hash
        for (auto& sg : sizeGroups)
        {
            vector<FileInfo>& group = sg.second;

            if (group.size() < 2)
                continue;

            unordered_map<size_t, vector<FileInfo>> hashGroups;

            for (const FileInfo& file : group)
            {
                bool ok = false;
                size_t h = fileContentHash(file.path, ok);

                if (!ok)
                    continue;

                hashGroups[h].push_back(file);
            }

            //  Collect exact duplicates
            for (auto& hg : hashGroups)
            {
                vector<FileInfo>& dup = hg.second;

                if (dup.size() < 2)
                    continue;

                exactGroupCount++;

                g_result += "Duplicate Set " + to_string(exactGroupCount);
                g_result += " (" + to_string(dup.size()) + " files)\n";

                for (const FileInfo& file : dup)
                {
                    g_result += "  " + file.path + "\n";
                }

                g_result += "\n";
            }
        }

        if (exactGroupCount == 0)
        {
            g_result += "No exact duplicates found.\n";
        }

        g_result += "\n";

        // SECTION B: SIMILAR NAMES 
        g_result += "SIMILAR NAMES\n";

        // Group files by normalized filename
        unordered_map<string, vector<FileInfo>> nameGroups;

        for (const FileInfo& file : files)
        {
            string baseName = getBaseName(file.path);
            string normalized = normalizeFilename(baseName);

            if (!normalized.empty())
            {
                nameGroups[normalized].push_back(file);
            }
        }

        int similarGroupCount = 0;

        // Collect similar name groups (only if more than 1 file)
        for (auto& ng : nameGroups)
        {
            vector<FileInfo>& group = ng.second;

            if (group.size() < 2)
                continue;

            similarGroupCount++;

            g_result += "Similar Group " + to_string(similarGroupCount);
            g_result += " (" + to_string(group.size()) + " files)\n";

            for (const FileInfo& file : group)
            {
                g_result += "  " + file.path + "\n";
            }

            g_result += "\n";
        }

        if (similarGroupCount == 0)
        {
            g_result += "No similar names found.\n";
        }

        return g_result.c_str();
    }
}
