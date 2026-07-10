// Написать решатель лабиринтов из .txt-файла
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <queue>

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

void ShowAll(const std::vector<std::vector<char>>& Labyrinth) {
    for (int i = 0; i < Labyrinth.size(); ++i) {
        for (int j = 0; j < Labyrinth[i].size(); ++j) {
            std::cout << Labyrinth[i][j];
        }
        std::cout << std::endl;
    }  
}

// Найдем все вершины
void Find_S_F_Vertices(std::vector<std::vector<char>>& Labyrinth, std::vector<std::pair<int, int>>& vertices, 
    std::pair<int, int>& start, std::pair<int, int>& finish) {
    for (int i = 0; i < Labyrinth.size(); ++i) {
        for (int j = 0; j < Labyrinth[i].size(); ++j) {
            if (Labyrinth[i][j] == 'S') {
                start.first = i;
                start.second = j;
                vertices.push_back(start);
                Labyrinth[i][j] = 'M';
            } else if (Labyrinth[i][j] == 'F') {
                finish.first = i;
                finish.second = j;
                vertices.push_back(finish);
                Labyrinth[i][j] = 'M';
            }
            /*Идея нахождения вершин - если возможно осуществить один из 4 вариантов: 
            вверх+вправо, вверх+влево, вниз+вправо, вниз+влево, то у нас имеется поворот(вершина)!*/
            if ((i > 0) && (i < Labyrinth.size() - 1) && (j > 0) && (j < Labyrinth[i].size() - 1) && (Labyrinth[i][j] == ' ')) {
                if (((Labyrinth[i][j + 1] == ' ') || (Labyrinth[i][j - 1] == ' ')) && ((Labyrinth[i + 1][j] == ' ') || (Labyrinth[i - 1][j] == ' '))) {
                    vertices.push_back({i, j});
                    Labyrinth[i][j] = 'M';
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
    std::vector<VERTICES>& vertices_neighbors) {
    for (int i = 0; i < vertices.size(); ++i) {
        // Север
        for (int j = vertices[i].first - 1; j >= 0; --j) {
            if (Labyrinth[j][vertices[i].second] == 'M') {
                vertices_neighbors[i].N = FastFind(vertices, j, vertices[i].second);
                break;
            } else if (Labyrinth[j][vertices[i].second] == '#') {
                break;
            }
        }
        // Юг
        for (int j = vertices[i].first + 1; j < Labyrinth.size(); ++j) {
            if (Labyrinth[j][vertices[i].second] == 'M') {
                vertices_neighbors[i].S = FastFind(vertices, j, vertices[i].second);
                break;
            } else if (Labyrinth[j][vertices[i].second] == '#') {
                break;
            }
        }
        // Запад
        for (int j = vertices[i].second - 1; j >= 0; --j) {
            if (Labyrinth[vertices[i].first][j] == 'M') {
                vertices_neighbors[i].W = FastFind(vertices, vertices[i].first, j);
                break;
            } else if (Labyrinth[vertices[i].first][j] == '#') {
                break;
            }
        }
        // Восток
        for (int j = vertices[i].second + 1; j < Labyrinth[0].size(); ++j) {
            if (Labyrinth[vertices[i].first][j] == 'M') {
                vertices_neighbors[i].E = FastFind(vertices, vertices[i].first, j);
                break;
            } else if (Labyrinth[vertices[i].first][j] == '#') {
                break;
            }
        }
    }
}

void ShowNeighbors(const std::vector<std::pair<int, int>>& vertices, const std::vector<VERTICES>& vertices_neighbors) {
    std::cout << "Vert:\t\tN:\tS:\tW:\tE:\t" << std::endl;
    for (int i = 0; i < vertices.size(); ++i) {
        std::cout << "(" << vertices[i].first << ", " << vertices[i].second << ") \t- ";
        
        if (vertices_neighbors[i].N != -1) 
        { std::cout << "(" << vertices[vertices_neighbors[i].N].first << ", " << vertices[vertices_neighbors[i].N].second << "), "; } 
        else { std::cout << "(-1, -1), "; }
        
        if (vertices_neighbors[i].S != -1) 
        { std::cout << "(" << vertices[vertices_neighbors[i].S].first << ", " << vertices[vertices_neighbors[i].S].second << "), "; } 
        else { std::cout << "(-1, -1), "; }
        
        if (vertices_neighbors[i].W != -1) 
        { std::cout << "(" << vertices[vertices_neighbors[i].W].first << ", " << vertices[vertices_neighbors[i].W].second << "), "; } 
        else { std::cout << "(-1, -1), "; }
        
        if (vertices_neighbors[i].E != -1) 
        { std::cout << "(" << vertices[vertices_neighbors[i].E].first << ", " << vertices[vertices_neighbors[i].E].second << ");" << std::endl;} 
        else { std::cout << "(-1, -1);" << std::endl; }
    }
}

void BFS(const std::vector<std::pair<int, int>>& vertices, const std::vector<VERTICES>& vertices_neighbors,
    std::vector<int>& winner_path, const int& start_id, const int& finish_id) {
    std::queue<int> Q;
    std::vector<bool> visited(vertices_neighbors.size(), false);
    std::vector<int> parent(vertices_neighbors.size(), -1);
    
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
        
        if ((vertices_neighbors[v].N != -1) && (visited[vertices_neighbors[v].N] == false)) {
            visited[vertices_neighbors[v].N] = true;
            parent[vertices_neighbors[v].N] = v;
            Q.push(vertices_neighbors[v].N);
        }
        if ((vertices_neighbors[v].S != -1) && (visited[vertices_neighbors[v].S] == false)) {
            visited[vertices_neighbors[v].S] = true;
            parent[vertices_neighbors[v].S] = v;
            Q.push(vertices_neighbors[v].S);
        }
        if ((vertices_neighbors[v].W != -1) && (visited[vertices_neighbors[v].W] == false)) {
            visited[vertices_neighbors[v].W] = true;
            parent[vertices_neighbors[v].W] = v;
            Q.push(vertices_neighbors[v].W);
        }
        if ((vertices_neighbors[v].E != -1) && (visited[vertices_neighbors[v].E] == false)) {
            visited[vertices_neighbors[v].E] = true;
            parent[vertices_neighbors[v].E] = v;
            Q.push(vertices_neighbors[v].E);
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
    ShowAll(Labyrinth);
    
    std::vector<VERTICES> vertices_neighbors(vertices.size(), {-1, -1, -1, -1});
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