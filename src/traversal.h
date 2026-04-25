#pragma once

#include <string>
#include <vector>
#include "fileinfo.h"

using namespace std;

vector<FileInfo> loadFilesFromFolder(const string& folderPath);
