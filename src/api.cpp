#include "database.h"
#include "traversal.h"
#include "duplicate.h"
#include "search.h"
#include "sort.h"
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

static const string DB_PATH = "data/files.db";
static DatabaseManager* g_dbManager = nullptr;
static string g_result;

static void init_database() {
    if (g_dbManager == nullptr) {
        g_dbManager = new DatabaseManager();
        g_dbManager->initialize(DB_PATH);
    }
}

extern "C" {
    void load_files(const char* path) {
        init_database();
        g_result = "";
        if (path == nullptr || path[0] == '\0') {
            g_result = "Error: Invalid path.";
            return;
        }
        if (loadFilesFromFolder(path, *g_dbManager)) {
            g_result = "Files loaded successfully.";
        } else {
            g_result = "Failed to load files.";
        }
    }

    const char* display_files() {
        init_database();
        g_result = g_dbManager->getDisplayFilesOutput();
        return g_result.c_str();
    }

    const char* search_files(const char* name) {
        init_database();
        if (name == nullptr || name[0] == '\0') {
            g_result = "Error: Search keyword cannot be empty.";
            return g_result.c_str();
        }
        vector<FileRecord> files = g_dbManager->fetchAllFiles();
        g_result = searchWithAlgorithm(files, name);
        return g_result.c_str();
    }

    const char* sort_files(const char* type) {
        init_database();
        if (type == nullptr || type[0] == '\0') {
            g_result = "Error: Sort type cannot be empty.";
            return g_result.c_str();
        }
        vector<FileRecord> files = g_dbManager->fetchAllFiles();
        g_result = sortWithAlgorithm(files, type);
        return g_result.c_str();
    }

    const char* find_duplicates() {
        init_database();
        vector<FileRecord> files = g_dbManager->fetchAllFiles();

        if (files.empty()) {
            g_result = "Database is empty. Load files first.";
            return g_result.c_str();
        }

        unordered_map<long long, vector<FileRecord>> sameSizeGroups;
        for (const FileRecord& file : files) {
            sameSizeGroups[file.size].push_back(file);
        }

        g_result = "";
        int duplicateGroupCount = 0;

        for (auto& sizeGroup : sameSizeGroups) {
            vector<FileRecord>& group = sizeGroup.second;
            if (group.size() < 2) {
                continue;
            }

            unordered_map<size_t, vector<FileRecord>> sameHashGroups;

            for (const FileRecord& file : group) {
                bool hashOk = false;
                size_t hashValue = fileContentHash(file.path, hashOk);

                if (!hashOk) {
                    continue;
                }

                sameHashGroups[hashValue].push_back(file);
            }

            for (auto& hashGroup : sameHashGroups) {
                vector<FileRecord>& duplicates = hashGroup.second;
                if (duplicates.size() < 2) {
                    continue;
                }

                duplicateGroupCount++;
                g_result += "Duplicate Group " + to_string(duplicateGroupCount);
                g_result += " (Size: " + to_string(duplicates[0].size) + " bytes)\n";

                for (const FileRecord& file : duplicates) {
                    g_result += "  " + file.path + "\n";
                }

                g_result += "\n";
            }
        }

        if (duplicateGroupCount == 0) {
            g_result = "No duplicates found.";
        }

        return g_result.c_str();
    }
}
