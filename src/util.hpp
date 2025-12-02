#ifndef UTIL_H
#define UTIL_H

#include <fstream>
#include <sstream>
#include <string>

std::string readFileContents(std::string path) {
    std::ifstream file(path);
    assert(file.is_open() != 0);

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

#endif