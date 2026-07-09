// Написать решатель лабиринтов из .txt-файла
#include <iostream>
#include <fstream>
#include <vector>
#include <string>

struct VERTICES{
    int x;
    int y;
    std::pair<int, int> friends[4];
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
    std::pair<int, int>& start, std::pair<int, int>& finish) {
    for (int i = 0; i < Labyrinth.size(); ++i) {
        for (int j = 0; j < Labyrinth[i].size(); ++j) {
            if (Labyrinth[i][j] == 'S') {
                start.first = i;
                start.second = j;
                vertices.push_back(start);
            } else if (Labyrinth[i][j] == 'F') {
                finish.first = i;
                finish.second = j;
                vertices.push_back(finish);
            }
            /*Идея нахождения вершин - если возможно осуществить один из 4 вариантов: 
            вверх+вправо, вверх+влево, вниз+вправо, вниз+влево, то у нас имеется поворот(вершина)!*/
            if ((i > 0) && (i < Labyrinth.size() - 1) && (j > 0) && (j < Labyrinth[i].size() - 1) && (Labyrinth[i][j] == ' ')) {
                if (((Labyrinth[i][j + 1] == ' ') || (Labyrinth[i][j - 1] == ' ')) && ((Labyrinth[i + 1][j] == ' ') || (Labyrinth[i - 1][j] == ' ')))
                    vertices.push_back({i, j});
            }
        }
    }  
}

// Проверка на стены
bool FastCheck(const std::vector<std::vector<char>>& Labyrinth, const std::pair<int, int>& A, const std::pair<int, int>& B) {
    if (A.first == B.first) {
        for (int i = std::min(A.second, B.second); i < std::max(A.second, B.second); ++i) {
            if (Labyrinth[A.first][i] == '#')
                return false;
        }
    } else if (A.second == B.second) {
        for (int i = std::min(A.first, B.first); i < std::max(A.first, B.first); ++i) {
            if (Labyrinth[i][B.second] == '#')
                return false;
        }
    }
    return true;
}

// Найдем длины всех ребер 
void FindMatrix(const std::vector<std::vector<char>>& Labyrinth, const std::vector<std::pair<int, int>>& vertices, 
    std::vector<std::pair<int, int>>& edges, std::vector<int>& edges_length) {
    std::pair<int, int> temporary;
    for (int i = 0; i < vertices.size() - 1; ++i) {
        for (int j = i + 1; j < vertices.size(); ++j) {
            if (vertices[i].first == vertices[j].first) {
                if (FastCheck(Labyrinth, vertices[i], vertices[j])) {
                    temporary.first = i;
                    temporary.second = j;
                    edges.push_back(temporary);
                    edges_length.push_back(std::abs(vertices[i].second - vertices[j].second));
                }
            } else if (vertices[i].second == vertices[j].second) {
                if (FastCheck(Labyrinth, vertices[i], vertices[j])) {
                    temporary.first = i;
                    temporary.second = j;
                    edges.push_back(temporary);
                    edges_length.push_back(std::abs(vertices[i].first - vertices[j].first));
                }
            } 
        }
    }
}

void ShowMatrix(const std::vector<std::pair<int, int>>& edges, const std::vector<int>& edges_length) {
    std::cout << "Vertic A:\tVertic B:\tLength:" << std::endl;
    for (int i = 0; i < edges.size(); ++i)
        std::cout << i + 1 << ") " << edges[i].first << "\t" << edges[i].second << "\t" << edges_length[i] << std::endl;
}

int main() {
    // std::ifstream file("labirint.txt"); 
    std::ifstream file("labyrinth_snake.txt"); 
    std::vector<std::vector<char>> Labyrinth;
    ToVector(file, Labyrinth);
    
    std::pair<int, int> start(0, 0), finish(0, 0);
    std::vector<std::pair<int, int>> vertices;
    // Найдем все вершины
    Find_S_F_Vertices(Labyrinth, vertices, start, finish);
    ShowAll(Labyrinth, vertices);
    
    // Найдем длины всех ребер 
    std::vector<std::pair<int, int>> edges;
    std::vector<int> edges_length;
    FindMatrix(Labyrinth, vertices, edges, edges_length);
    // ShowMatrix(edges, edges_length);
    
    return 0;
}