#include "traversal.h"

#include <chrono>
#include <filesystem>
#include <string>
#include <vector>

using namespace std;
namespace fs = filesystem;

static long long toUnixTimestamp(const fs::file_time_type& fileTime) 
{
    auto systemTime = chrono::time_point_cast<chrono::system_clock::duration>(
        fileTime - fs::file_time_type::clock::now() + chrono::system_clock::now());

    return static_cast<long long>(chrono::system_clock::to_time_t(systemTime));
}

bool loadFilesFromFolder(const string& folderPath, DatabaseManager& dbManager) 
{
    fs::path rootPath(folderPath);

    if (!fs::exists(rootPath) || !fs::is_directory(rootPath)) 
    {
        return false;
    }

    vector<fs::path> stack;
    stack.push_back(rootPath);

    int loadedCount = 0;
    int skippedCount = 0;

    while (!stack.empty()) 
    {
        fs::path currentPath = stack.back();
        stack.pop_back();

        std::error_code dirError;
        fs::directory_iterator it(currentPath, fs::directory_options::skip_permission_denied, dirError);

        if (dirError) 
        {
            continue;
        }

        for (const auto& entry : it) 
        {
            try 
            {
                if (entry.is_directory()) 
                {
                    stack.push_back(entry.path());
                } 
                else if (entry.is_regular_file()) 
                {
                    string name = entry.path().filename().string();
                    string fullPath = entry.path().string();
                    long long size = static_cast<long long>(entry.file_size());
                    long long date = toUnixTimestamp(entry.last_write_time());

                    if (dbManager.insertFile(name, fullPath, size, date)) 
                    {
                        loadedCount++;
                    }
                    else 
                    {
                        skippedCount++;
                    }
                }
            } 
            catch (const exception&) 
            {
                skippedCount++;
            }
        }
    }

    return true;
}
