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

std::vector<std::string> split(std::string_view str, char delimiter) {
    std::vector<std::string> res;
    size_t pos = 0;
    while(pos < str.size()){
        const auto second = str.find_first_of(delimiter, pos);
        if(pos != second)
            res.emplace_back(str.substr(pos,second-pos));
        
        if(second == std::string_view::npos)
            break;
        
        pos = second + 1;
    }
    return res;
}
