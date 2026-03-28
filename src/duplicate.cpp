#include "duplicate.h"

#include <fstream>
#include <sstream>
#include <string>

using namespace std;

size_t fileContentHash(const string& filePath, bool& ok) {
    ifstream input(filePath, ios::binary);
    if (!input.is_open()) {
        ok = false;
        return 0;
    }

    ostringstream buffer;
    buffer << input.rdbuf();

    if (buffer.fail()) {
        ok = false;
        return 0;
    }

    ok = true;
    return hash<string>{}(buffer.str());
}
