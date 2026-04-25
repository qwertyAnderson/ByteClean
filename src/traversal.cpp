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

vector<FileInfo> loadFilesFromFolder(const string& folderPath) 
{
    vector<FileInfo> result;
    fs::path rootPath(folderPath);

    if (!fs::exists(rootPath) || !fs::is_directory(rootPath)) 
    {
        return result;
    }

    vector<fs::path> stack;
    stack.push_back(rootPath);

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
                    FileInfo info;
                    info.name = entry.path().filename().string();
                    info.path = entry.path().string();
                    info.size = static_cast<long long>(entry.file_size());
                    info.modifiedTime = toUnixTimestamp(entry.last_write_time());

                    result.push_back(info);
                }
            } 
            catch (const exception&) 
            {
                continue;
            }
        }
    }

    return result;
}
