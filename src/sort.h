#pragma once

#include "fileinfo.h"
#include <string>
#include <vector>

using namespace std;

string sortWithAlgorithm(vector<FileInfo> files, const string& sortType);
void mergeSortByField(vector<FileInfo>& files, int left, int right, const string& field);
void merge(vector<FileInfo>& files, int left, int middle, int right, const string& field);
