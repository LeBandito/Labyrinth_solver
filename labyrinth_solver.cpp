// Написать решатель лабиринтов из .txt-файла
#include <iostream>
#include <fstream>
#include <vector>
#include <string>

struct VERTICES{
    int N;
    int S;
    int W;
    int E;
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

bool ShowAllTemp(const int& y, const int& x, const std::vector<std::pair<int, int>>& vertices) {
    for (const std::pair<int, int>& V : vertices) {
        if ((V.first == y) && (V.second == x))
            return true;
    }
    return false;
}

void ShowAll(const std::vector<std::vector<char>>& Labyrinth, const std::vector<std::pair<int, int>>& vertices) {
    for (int i = 0; i < Labyrinth.size(); ++i) {
        for (int j = 0; j < Labyrinth[i].size(); ++j) {
            if (ShowAllTemp(i, j, vertices)) {
                std::cout << "M";
            } else {
                std::cout << Labyrinth[i][j];
            }
        }
        std::cout << std::endl;
    }  
}

// Найдем все вершины
void Find_S_F_Vertices(const std::vector<std::vector<char>>& Labyrinth, std::vector<std::pair<int, int>>& vertices, 
    std::vector<std::vector<bool>>& vertices_matrix, std::pair<int, int>& start, std::pair<int, int>& finish) {
    for (int i = 0; i < Labyrinth.size(); ++i) {
        for (int j = 0; j < Labyrinth[i].size(); ++j) {
            if (Labyrinth[i][j] == 'S') {
                start.first = i;
                start.second = j;
                vertices.push_back(start);
                vertices_matrix[i][j] = true;
            } else if (Labyrinth[i][j] == 'F') {
                finish.first = i;
                finish.second = j;
                vertices.push_back(finish);
                vertices_matrix[i][j] = true;
            }
            /*Идея нахождения вершин - если возможно осуществить один из 4 вариантов: 
            вверх+вправо, вверх+влево, вниз+вправо, вниз+влево, то у нас имеется поворот(вершина)!*/
            if ((i > 0) && (i < Labyrinth.size() - 1) && (j > 0) && (j < Labyrinth[i].size() - 1) && (Labyrinth[i][j] == ' ')) {
                if (((Labyrinth[i][j + 1] == ' ') || (Labyrinth[i][j - 1] == ' ')) && ((Labyrinth[i + 1][j] == ' ') || (Labyrinth[i - 1][j] == ' '))) {
                    vertices.push_back({i, j});
                    vertices_matrix[i][j] = true;
                }
            }
        }
    }  
}

int FastFind(const std::vector<std::pair<int, int>>& vertices, const int& y, const int& x) {
    for (int i = 0; i < vertices.size(); ++i) {
        if ((vertices[i].first == y) && (vertices[i].second == x))
            return i; 
    }
    return -1;
}

void FindNeighbors(const std::vector<std::pair<int, int>>& vertices, const std::vector<std::vector<char>>& Labyrinth,
    const std::vector<std::vector<bool>>& vertices_matrix, std::vector<VERTICES>& vertices_neighbors) {
    for (int i = 0; i < vertices.size(); ++i) {
        // Север
        for (int j = vertices[i].first; j > 0; --j) {
            if (vertices_matrix[j][vertices[i].second] && (Labyrinth[j][vertices[i].second] != '#')) {
                vertices_neighbors[i].N = FastFind(vertices, j, vertices[i].second);
                break;
            }
        }
        // Юг
        for (int j = vertices[i].first; j < Labyrinth.size(); ++j) {
            if (vertices_matrix[j][vertices[i].second] && (Labyrinth[j][vertices[i].second] != '#')) {
                vertices_neighbors[i].S = FastFind(vertices, j, vertices[i].second);
                break;
            }
        }
        // Запад
        for (int j = vertices[i].second; j > 0; --j) {
            if (vertices_matrix[vertices[i].first][j] && (Labyrinth[vertices[i].first][j] != '#')) {
                vertices_neighbors[i].W = FastFind(vertices, vertices[i].first, j);
                break;
            }
        }
        // Восток
        for (int j = vertices[i].second; j < Labyrinth[0].size(); ++j) {
            if (vertices_matrix[vertices[i].first][j] && (Labyrinth[vertices[i].first][j] != '#')) {
                vertices_neighbors[i].E = FastFind(vertices, vertices[i].first, j);
                break;
            }
        }
    }
}

void ShowNeighbors(const std::vector<std::pair<int, int>>& vertices, const std::vector<VERTICES>& vertices_neighbors) {
    std::cout << "Vert:\tN:\tS:\tW:\tE:\t" << std::endl;
    for (int i = 0; i < vertices.size(); ++i) {
        std::cout << "(" << vertices[i].first << ", " << vertices[i].second << ") - " << 
        vertices_neighbors[i].N << "\t" << vertices_neighbors[i].S << "\t" << 
        vertices_neighbors[i].W << "\t" << vertices_neighbors[i].E << "\t" << std::endl;
    }
}

int main() {
    // std::ifstream file("labirint.txt"); 
    std::ifstream file("labyrinth_snake.txt");
    std::vector<std::vector<char>> Labyrinth;
    ToVector(file, Labyrinth);
    
    std::pair<int, int> start(0, 0), finish(0, 0);
    std::vector<std::pair<int, int>> vertices;
    std::vector<std::vector<bool>> vertices_matrix(Labyrinth.size(), std::vector<bool>(Labyrinth[0].size(), false));
    // Найдем все вершины
    Find_S_F_Vertices(Labyrinth, vertices, vertices_matrix, start, finish);
    ShowAll(Labyrinth, vertices);
    
    std::vector<VERTICES> vertices_neighbors(vertices.size(), {0, 0, 0, 0});
    FindNeighbors(vertices, Labyrinth, vertices_matrix, vertices_neighbors);
    ShowNeighbors(vertices, vertices_neighbors);
    
    return 0;
}