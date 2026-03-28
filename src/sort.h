#pragma once

#include "database.h"
#include <string>
#include <vector>

using namespace std;

string sortWithAlgorithm(vector<FileRecord> files, const string& sortType);
void mergeSortByField(vector<FileRecord>& files, int left, int right, const string& field);
void merge(vector<FileRecord>& files, int left, int middle, int right, const string& field);
