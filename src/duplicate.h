#pragma once

#include <string>
#include <vector>
#include "fileinfo.h"

size_t fileContentHash(const std::string& filePath, bool& ok);

std::string buildDuplicateReport(const std::vector<FileInfo>& files);