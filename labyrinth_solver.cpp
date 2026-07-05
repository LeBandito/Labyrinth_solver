// Написать решатель лабиринтов из .txt-файла
#include <iostream>
#include <fstream>
#include <vector>
#include <string>

struct DATA{
    int num_a;
    int num_b;
    int length;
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
            // Идея нахождения вершин: если вокруг дорожной клетки больше 2 таких же дорожных - это вершина(помимо вперед и назад есть, например, вправо). 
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
void FindMatrix(const std::vector<std::vector<char>>& Labyrinth, const std::vector<std::pair<int, int>>& vertices, std::vector<DATA>& matrix) {
    DATA temporary;
    for (int i = 0; i < vertices.size() - 1; ++i) {
        for (int j = i + 1; j < vertices.size(); ++j) {
            if (vertices[i].first == vertices[j].first) {
                if (FastCheck(Labyrinth, vertices[i], vertices[j])) {
                    temporary.num_a = i;
                    temporary.num_b = j;
                    temporary.length = std::abs(vertices[i].second - vertices[j].second);
                    matrix.push_back(temporary);
                }
            } else if (vertices[i].second == vertices[j].second) {
                if (FastCheck(Labyrinth, vertices[i], vertices[j])) {
                    temporary.num_a = i;
                    temporary.num_b = j;
                    temporary.length = std::abs(vertices[i].first - vertices[j].first);
                    matrix.push_back(temporary);
                }
            } 
        }
    }
}

void ShowMatrix(const std::vector<DATA>& matrix) {
    std::cout << "Vertic A:\tVertic B:\tLength:" << std::endl;
    int count(1);
    for (const DATA& M : matrix) {
        std::cout << count << ") " << M.num_a << "\t" << M.num_b << "\t" << M.length << std::endl;
        ++count;
    }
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
    
    // Найдем длины всех ребер 
    std::vector<DATA> matrix;
    FindMatrix(Labyrinth, vertices, matrix);
    // ShowMatrix(matrix);

    
    
    return 0;
}