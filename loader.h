#ifndef LOADER_H
#define LOADER_H

#include <map>
#include <vector>
#include <string>
#include "console.h"


class Loader
{
public:
    Loader(Console& console);
    ~Loader();

    void WriteInMap(std::string line, std::vector<std::vector<std::string>>& CMap);
    std::string ReadC(const std::string& filename);
    std::vector<std::string> ReadP(const std::string& filename);
    std::vector<std::string> ReadT(const std::string& filename);
    std::vector<std::string> ReadG(const std::string& filename, std::vector<std::vector<std::string>>& CMap);
    
private:

    Console console;

    std::string makeSpacesTransparent(std::string str, std::string toReplace1, std::string replacement);
};

#endif
