#pragma once

#include <sqlite3.h>

#include <string>
#include <vector>

using namespace std;

struct FileRecord 
{
    int id;
    string name;
    string path;
    long long size;
    long long date;
};

class DatabaseManager 
{
public:
    DatabaseManager();
    ~DatabaseManager();

    bool initialize(const string& dbPath);

    bool insertFile(const string& name, const string& path, long long size, long long date);

    vector<FileRecord> fetchAllFiles();

    // Display all files with formatting
    string getDisplayFilesOutput();

private:
    sqlite3* db;

    bool createTable();
    bool runSimpleQuery(const string& query);
    string formatDate(long long timestamp);
};
