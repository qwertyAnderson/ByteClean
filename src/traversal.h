#pragma once

#include <string>

#include "database.h"

using namespace std;

bool loadFilesFromFolder(const string& folderPath, DatabaseManager& dbManager);
