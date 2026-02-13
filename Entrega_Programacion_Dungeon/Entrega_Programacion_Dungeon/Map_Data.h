#ifndef MAP_DATA_H


#include <vector>
#include <string>

struct Map {
    std::vector<std::string> grid;
    int rows;
    int cols;
};

bool LoadMap(const std::string& filename, Map& map, int& startR, int& startC);
void PrintMap(const Map& map, int playerR, int playerC);

#endif

