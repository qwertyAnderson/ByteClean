#pragma once

#include <string>
#include <vector>
#include "fileinfo.h"

using namespace std;

void saveToFile(const vector<FileInfo>& files);
vector<FileInfo> loadFromFile();
