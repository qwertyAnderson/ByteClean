#include "database.h"

#include <filesystem>
#include <iomanip>
#include <sstream>
#include <string>
#include <ctime>

using namespace std;

DatabaseManager::DatabaseManager() : db(nullptr) {}

DatabaseManager::~DatabaseManager() {
    if (db != nullptr) {
        sqlite3_close(db);
        db = nullptr;
    }
}

bool DatabaseManager::initialize(const string& dbPath) {
    filesystem::path dbFile(dbPath);
    filesystem::path parent = dbFile.parent_path();

    if (!parent.empty()) {
        error_code ec;
        filesystem::create_directories(parent, ec);
    }

    if (sqlite3_open(dbPath.c_str(), &db) != SQLITE_OK) {
        return false;
    }

    return createTable();
}

bool DatabaseManager::createTable() {
    const string query =
        "CREATE TABLE IF NOT EXISTS FILES("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
        "NAME TEXT,"
        "PATH TEXT UNIQUE,"
        "SIZE INTEGER,"
        "DATE INTEGER"
        ");";

    return runSimpleQuery(query);
}

bool DatabaseManager::runSimpleQuery(const string& query) {
    char* errorMessage = nullptr;

    if (sqlite3_exec(db, query.c_str(), nullptr, nullptr, &errorMessage) != SQLITE_OK) {
        sqlite3_free(errorMessage);
        return false;
    }

    return true;
}

bool DatabaseManager::insertFile(const string& name, const string& path, long long size, long long date) {
    const string query = "INSERT OR IGNORE INTO FILES(NAME, PATH, SIZE, DATE) VALUES(?, ?, ?, ?);";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, path.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmt, 3, size);
    sqlite3_bind_int64(stmt, 4, date);

    int stepResult = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (stepResult != SQLITE_DONE) {
        return false;
    }

    return true;
}

string DatabaseManager::formatDate(long long timestamp) {
    time_t rawTime = static_cast<time_t>(timestamp);
    tm localTime = {};
#ifdef _WIN32
    localtime_s(&localTime, &rawTime);
#else
    localtime_r(&rawTime, &localTime);
#endif

    ostringstream out;
    out << put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

vector<FileRecord> DatabaseManager::fetchAllFiles() {
    vector<FileRecord> files;
    const std::string query = "SELECT * FROM FILES;";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        return files;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        FileRecord record;
        record.id = sqlite3_column_int(stmt, 0);

        const unsigned char* name = sqlite3_column_text(stmt, 1);
        const unsigned char* path = sqlite3_column_text(stmt, 2);

        record.name = (name == nullptr) ? "" : reinterpret_cast<const char*>(name);
        record.path = (path == nullptr) ? "" : reinterpret_cast<const char*>(path);
        record.size = sqlite3_column_int64(stmt, 3);
        record.date = sqlite3_column_int64(stmt, 4);

        files.push_back(record);
    }

    sqlite3_finalize(stmt);
    return files;
}

string DatabaseManager::getDisplayFilesOutput() {
    string output;
    const string query = "SELECT * FROM FILES;";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        return "Failed to retrieve files.";
    }

    int rowCount = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const unsigned char* name = sqlite3_column_text(stmt, 1);
        const unsigned char* path = sqlite3_column_text(stmt, 2);
        long long size = sqlite3_column_int64(stmt, 3);
        long long date = sqlite3_column_int64(stmt, 4);

        output += (name == nullptr ? "" : reinterpret_cast<const char*>(name));
        output += " | ";
        output += to_string(size);
        output += " | ";
        output += (path == nullptr ? "" : reinterpret_cast<const char*>(path));
        output += " | ";
        output += formatDate(date);
        output += "\n";
        rowCount++;
    }

    sqlite3_finalize(stmt);

    if (rowCount == 0) {
        return "Database is empty. Load files first.";
    }

    return output;
}
