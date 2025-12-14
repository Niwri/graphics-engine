#include "util.h"
#include <iostream>

std::string readFileContents(std::string path) {
    std::ifstream file(path);
    std::cout << "Trying to open: " << path << std::endl;
    assert(file.is_open() != 0);

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}