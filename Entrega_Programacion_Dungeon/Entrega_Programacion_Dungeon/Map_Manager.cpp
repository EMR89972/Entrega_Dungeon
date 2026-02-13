#include "Map_Data.h"
#include <fstream>
#include <iostream>
using namespace std;

bool LoadMap(const std::string& filename, Map& map, int& startRow, int& startCol) {
    std::ifstream file(filename);
    if (!file) {
        std::cout << "No se pudo abrir " << filename << "\n";
        return false;
    }

    map.grid.clear();
    string line;
    int r = 0;
    startRow = startCol = -1;

    while (std::getline(file, line)) {

        
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n' || line.back() == ' ')) {
            line.pop_back();
        }

        // Detect CSV
        bool isCSV = (line.find(',') != std::string::npos);

       string File_Check;
        if (isCSV) {
            for (char c : line)
                if (c != ',') File_Check += c;
        }
        else {
            File_Check = line;
        }

        map.grid.push_back(File_Check);

        // Detect player start
        for (int c = 0; c < (int)File_Check.size(); c++) {
            if (File_Check[c] == 'P') {
                startRow = r;
                startCol = c;
            }
        }

        r++;
    }

    map.rows = map.grid.size();
    map.cols = (map.rows > 0 ? map.grid[0].size() : 0);

    if (startRow == -1) {
        std::cout << "No se encontró P en el mapa.\n";
        return false;
    }

    map.grid[startRow][startCol] = '.';
    return true;
}

void PrintMap(const Map& map, int playerRow, int playerCol) {
    system("cls");
    for (int r = 0; r < map.rows; r++) {
        for (int c = 0; c < map.cols; c++) {
            if (r == playerRow && c == playerCol)
                std::cout << 'P';
            else
                std::cout << map.grid[r][c];
        }
        std::cout << "\n";
    }
}
