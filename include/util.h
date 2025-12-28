#ifndef UTIL_H
#define UTIL_H

#include <fstream>
#include <sstream>
#include <cassert>
#include <string>
#include <vector>

std::string readFileContents(std::string path);

std::vector<std::string> split(std::string_view str, char delimiter);

#endif