#include "file_storage.h"
#include "fileinfo.h"

#include <fstream>
#include <sstream>
#include <filesystem>
#include <iostream>

using namespace std;
namespace fs = filesystem;




static const string FILE_PATH = "data/files.txt";

void saveToFile(const vector<FileInfo>& files) 
{
    fs::path filePath(FILE_PATH);
    fs::path parent = filePath.parent_path();

    // Create data/ directory if not exists
    if (!parent.empty()) 
    {
        error_code ec;
        fs::create_directories(parent, ec);
    }

    // Create and write to files.txt
    ofstream file(FILE_PATH, ios::out);
    
    if (!file.is_open()) 
    {
        return;
    }

    // Write each file as: name|size|path|modifiedTime
    for (const FileInfo& info : files) 
    {
        file << info.name << "|"
             << info.size << "|"
             << info.path << "|"
             << info.modifiedTime << "\n";
    }

    file.close();
}

vector<FileInfo> loadFromFile() 
{
    vector<FileInfo> files;
    ifstream file(FILE_PATH, ios::in);

    if (!file.is_open()) 
    {
        return files;
    }

    string line;
    while (getline(file, line)) 
    {
        if (line.empty()) 
        {
            continue;
        }

        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);
        size_t pos3 = line.find('|', pos2 + 1);

        if (pos1 == string::npos || pos2 == string::npos || pos3 == string::npos) 
        {
            continue;
        }

        FileInfo info;
        info.name = line.substr(0, pos1);
        info.size = stoll(line.substr(pos1 + 1, pos2 - pos1 - 1));
        info.path = line.substr(pos2 + 1, pos3 - pos2 - 1);
        info.modifiedTime = stoll(line.substr(pos3 + 1));

        files.push_back(info);
    }

    file.close();
    return files;
}
