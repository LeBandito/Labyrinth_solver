// Написать решатель лабиринтов из .txt-файла
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <queue>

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

void ShowAll(const std::vector<std::vector<char>>& Labyrinth) {
    for (int i = 0; i < Labyrinth.size(); ++i) {
        for (int j = 0; j < Labyrinth[i].size(); ++j) {
            std::cout << Labyrinth[i][j];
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
                if (((Labyrinth[i][j + 1] == ' ') || (Labyrinth[i][j - 1] == ' ')) && ((Labyrinth[i + 1][j] == ' ') || (Labyrinth[i - 1][j] == ' '))) {
                    vertices.push_back({i, j});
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

bool CheckWall(const std::vector<std::vector<char>>& Labyrinth, const std::pair<int, int>& A, const std::pair<int, int>& B) {
    if (A.first == B.first) {
        for (int i = std::min(A.second, B.second) + 1; i < std::max(A.second, B.second); ++i) {
            if (Labyrinth[A.first][i] == '#') 
                return false;
        }
    } else if (A.second == B.second) {
        for (int i = std::min(A.first, B.first) + 1; i < std::max(A.first, B.first); ++i) {
            if (Labyrinth[i][A.second] == '#') 
                return false;
        }
    }
    return true;
}

void FindNeighbors(const std::vector<std::pair<int, int>>& vertices, const std::vector<std::vector<char>>& Labyrinth, 
    std::vector<std::vector<bool>>& vertices_neighbors) {
    for (int i = 0; i < vertices.size() - 1; ++i) {
        for (int j = i + 1; j < vertices.size(); ++j) {
            if ((vertices[i].first == vertices[j].first) || (vertices[i].second == vertices[j].second)) {
                vertices_neighbors[i][j] = CheckWall(Labyrinth, vertices[i], vertices[j]);
                vertices_neighbors[j][i] = CheckWall(Labyrinth, vertices[i], vertices[j]);
            }
        }
    }
}

void ShowNeighbors(const std::vector<std::pair<int, int>>& vertices, const std::vector<std::vector<bool>>& vertices_neighbors) {
    std::cout << "Vert:\t" << std::endl;
    for (int i = 0; i < vertices.size(); ++i) {
        std::cout << "(" << vertices[i].first << ", " << vertices[i].second << "):" << std::endl;
        
        for (int j = 0; j < vertices_neighbors[i].size(); ++j) {
            if (vertices_neighbors[i][j])
                std::cout << "(" << vertices[j].first << ", " << vertices[j].second << "), ";
        }
        std::cout << std::endl;
    }
}

void BFS(const std::vector<std::pair<int, int>>& vertices, const std::vector<std::vector<bool>>& vertices_neighbors,
    std::vector<int>& winner_path, const int& start_id, const int& finish_id) {
    std::queue<int> Q;
    std::vector<bool> visited(vertices.size(), false);
    std::vector<int> parent(vertices.size(), -1);
    
    visited[start_id] = true;
    Q.push(start_id);
    
    while (!Q.empty()) {
        int v = Q.front();
        Q.pop();
        if (v == finish_id) {
            int current = finish_id;
            while (current != -1) {
                winner_path.push_back(current);
                current = parent[current];
            }
            break;
        }
        
        for (int i = 0; i < vertices_neighbors[v].size(); ++i) {
            if ((vertices_neighbors[v][i] || vertices_neighbors[i][v]) && (!visited[i])) {
                visited[i] = true;
                parent[i] = v;
                Q.push(i);
            }
        }
    }
}

bool FastCheck(const std::vector<std::pair<int, int>>& vertices, const std::vector<int>& winner_path, const int& y, const int& x) {
    for (int i = 0; i < winner_path.size(); ++i) {
        if ((vertices[winner_path[i]].first == y) && (vertices[winner_path[i]].second == x)) 
            return true;
    }
    return false;
}

void ShowWinnerRoute(const std::vector<std::vector<char>>& Labyrinth, const std::vector<std::pair<int, int>>& vertices, const std::vector<int>& winner_path) {
    for (int i = 0; i < Labyrinth.size(); ++i) {
        for (int j = 0; j < Labyrinth[i].size(); ++j) {
            if (FastCheck(vertices, winner_path, i, j)) {
                std::cout << "0";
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
    
    std::pair<int, int> start(0, 0), finish(0, 0);
    std::vector<std::pair<int, int>> vertices;
    // Найдем все вершины
    Find_S_F_Vertices(Labyrinth, vertices, start, finish);
    // ShowAll(Labyrinth);
    
    // Все же лучше матрица смежности масок
    std::vector<std::vector<bool>> vertices_neighbors(vertices.size(), std::vector<bool>(vertices.size(), false));
    FindNeighbors(vertices, Labyrinth, vertices_neighbors);
    // ShowNeighbors(vertices, vertices_neighbors);
    
    int start_id = FastFind(vertices, start.first, start.second);
    int finish_id = FastFind(vertices, finish.first, finish.second);
    std::vector<int> winner_path;
    BFS(vertices, vertices_neighbors, winner_path, start_id, finish_id);
    
    std::cout << "AAAAAAAAAAAAAAA" << std::endl;
    ShowWinnerRoute(Labyrinth, vertices, winner_path);
    
    return 0;
}