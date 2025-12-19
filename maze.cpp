#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <map>
#include <string>

using namespace std;

struct Cell {
    int row, col;
    bool operator==(const Cell& other) const {
        return row == other.row && col == other.col;
    }
    string toString() const {
        return to_string(row) + "," + to_string(col);
    }
};

struct Move {
    string direction;
    int distance;
    string toString() const {
        return direction + "-" + to_string(distance);
    }
};

struct State {
    Cell position;
    vector<Move> path;
};

class MazeGraph {
private:
    int rows, cols;
    vector<vector<string>> maze;
    Cell start, goal;

    map<string, pair<int,int>> directionMap = {
        {"N",{-1,0}}, {"S",{1,0}}, {"E",{0,1}}, {"W",{0,-1}},
        {"NE",{-1,1}}, {"NW",{-1,-1}}, {"SE",{1,1}}, {"SW",{1,-1}}
    };

public:
    bool readInput(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) return false;

        file >> rows >> cols;
        file >> start.row >> start.col;
        start.row--; start.col--;

        maze.resize(rows, vector<string>(cols));

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                file >> maze[i][j];
                if (maze[i][j] == "J") goal = {i, j};
            }
        }
        return true;
    }

    bool isValid(int r, int c) {
        return r >= 0 && r < rows && c >= 0 && c < cols;
    }

    vector<pair<Cell, Move>> getNeighbors(const Cell& cur) {
        vector<pair<Cell, Move>> neighbors;
        string arrow = maze[cur.row][cur.col];

        if (arrow == "X") return neighbors;

        auto it = directionMap.find(arrow);
        if (it == directionMap.end()) return neighbors;

        int dr = it->second.first;
        int dc = it->second.second;

        for (int dist = 3; dist <= 4; dist++) {
            bool blocked = false;

            for (int step = 1; step <= dist; step++) {
                int r = cur.row + dr * step;
                int c = cur.col + dc * step;

                if (!isValid(r, c) || maze[r][c] == "X") {
                    blocked = true;
                    break;
                }
            }

            if (!blocked) {
                neighbors.push_back({
                    {cur.row + dr * dist, cur.col + dc * dist},
                    {arrow, dist}
                });
            }
        }
        return neighbors;
    }

    vector<Move> solveBFS() {
        queue<State> q;
        map<string,bool> visited;

        q.push({start, {}});
        visited[start.toString()] = true;

        while (!q.empty()) {
            State cur = q.front(); q.pop();

            if (cur.position == goal) return cur.path;

            for (auto &n : getNeighbors(cur.position)) {
                if (!visited[n.first.toString()]) {
                    visited[n.first.toString()] = true;
                    State next = {n.first, cur.path};
                    next.path.push_back(n.second);
                    q.push(next);
                }
            }
        }
        return {};
    }

    void writeOutput(const string& filename, const vector<Move>& path) {
        ofstream file(filename);
        for (size_t i = 0; i < path.size(); i++) {
            if (i) file << " ";
            file << path[i].toString();
        }
        file << endl;
    }
};

int main() {
    MazeGraph g;
    if (!g.readInput("input.txt")) return 1;

    auto sol = g.solveBFS();
    if (sol.empty()) {
        cout << "No solution found!" << endl;
        return 1;
    }

    g.writeOutput("output.txt", sol);
    cout << "Solution found with " << sol.size() << " moves." << endl;
}
