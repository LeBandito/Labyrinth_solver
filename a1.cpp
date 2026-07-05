// Написать решатель лабиринтов из .txt-файла

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

struct EDGES {
    int start_x;
    int start_y;
    int finish_x;
    int finish_y;
};    

void ToVector(std::ifstream& file, std::vector<std::vector<char>>& Labyrinth) {
    std::string temporary;
    while (std::getline(file, temporary)) {
        std::vector<char> row;
        for (const char& L : temporary)
            row.push_back(L);
        Labyrinth.push_back(row);
    }
    
    file.close();
}

void ShowData(const std::vector<std::vector<char>>& Labyrinth) {
    std::cout << "The Labyrinth: " << std::endl;
    for (int i = 0; i < Labyrinth.size(); ++i) {
        for (int j = 0; j < Labyrinth[i].size(); ++j) {
            std::cout << Labyrinth[i][j];
        }
        std::cout << std::endl;
    }
}

void Find_S_F_Vertices(const std::vector<std::vector<char>>& Labyrinth, std::vector<std::pair<int, int>>& vertices, 
    std::pair<int, int>& start, std::pair<int, int>& finish) {
    for (int i = 0; i < Labyrinth.size(); ++i) {
        for (int j = 0; j < Labyrinth[i].size(); ++j) {
            if (Labyrinth[i][j] == 'S') {
                start.first = j;
                start.second = i;
            } else if (Labyrinth[i][j] == 'F') {
                finish.first = j;
                finish.second = i;
            }
            // Идея нахождения вершин: если вокруг дорожной клетки больше 2 таких же дорожных - это вершина(помимо вперед и назад есть, например, вправо). 
            if ((i > 0) && (i < Labyrinth.size() - 1) && (j > 0) && (j < Labyrinth[i].size() - 1) && (Labyrinth[i][j] == ' ')) {
                if (((Labyrinth[i][j + 1] == ' ') || (Labyrinth[i][j - 1] == ' ')) && ((Labyrinth[i + 1][j] == ' ') || (Labyrinth[i - 1][j] == ' ')))
                    vertices.push_back({i, j});
            }
        }
    }
}

bool TemporaryFind(const int y, const int x, const std::vector<std::pair<int, int>>& vertices) {
    for (const std::pair<int, int>& V : vertices) {
        if ((V.first == y) && (V.second == x))
            return true;
    }
    return false;
}

void Temporary(const std::vector<std::vector<char>>& Labyrinth, const std::vector<std::pair<int, int>>& vertices) {
    std::cout << "The Labyrinth_bruh: " << std::endl;
    for (int i = 0; i < Labyrinth.size(); ++i) {
        for (int j = 0; j < Labyrinth[i].size(); ++j) {
            if (TemporaryFind(i, j, vertices)) {
                std::cout << "W";
            } else {
                std::cout << Labyrinth[i][j];
            }
        }
        std::cout << std::endl;
    }
}

int main() {
    // std::ifstream file("labirint.txt"); 
    std::ifstream file("labyrinth_snake.txt"); 
    std::vector<std::vector<char>> Labyrinth;
    ToVector(file, Labyrinth);
    ShowData(Labyrinth);
    
    std::pair<int, int> start(0, 0), finish(0, 0);
    std::vector<std::pair<int, int>> vertices;
    Find_S_F_Vertices(Labyrinth, vertices, start, finish);
    std::cout << "Start: (" << start.first << ", " << start.second << ")\t" << "Finish: (" << finish.first << ", " << finish.second << ")" << std::endl;
    
    Temporary(Labyrinth, vertices);
    
    std::vector<EDGES> Labyrinth_edges;
    
    
    
    return 0;
}