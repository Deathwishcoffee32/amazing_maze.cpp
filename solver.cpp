// lei-lani perez CS 2281
#include <stdexcept>
#include <iostream>
#include <deque>
#include <algorithm>
#include "solver.h"

#include <queue>

using namespace std;

// Helper: find the starting character in the maze.
// Sets x (column) and y (row) and returns true if found.
static bool findStart(const vector<string>& theMaze, int& x, int& y, char startChar = 'S') {
    for (int i = 0; i < (int)theMaze.size(); i++) {
        for (int j = 0; j < (int)theMaze[i].size(); j++) {
            if (startChar == theMaze[i][j]) {
                x = j;
                y = i;
                return true;
            }
        }
    }
    return false;
}

static void printMaze(const vector<string>& theMaze) {
    for (const auto& s: theMaze)
        cout << s << endl;
}

// --- Provided implementation ---

static bool makeAMove(vector<string>& theMaze, int x, int y) {
    if (theMaze[y][x] == '+') return false;
    if (theMaze[y][x] == 'O') return false;
    if (theMaze[y][x] == ' ' && (x == 0 || y == 0 ||
        y == (int)theMaze.size() - 1 || x == (int)theMaze[y].length() - 1)) {
        theMaze[y][x] = 'X';
        return true;
    }
    theMaze[y][x] = 'O';
    if (makeAMove(theMaze, x, y + 1)) { theMaze[y][x] = 'X'; return true; }
    if (makeAMove(theMaze, x, y - 1)) { theMaze[y][x] = 'X'; return true; }
    if (makeAMove(theMaze, x - 1, y)) { theMaze[y][x] = 'X'; return true; }
    if (makeAMove(theMaze, x + 1, y)) { theMaze[y][x] = 'X'; return true; }
    return false;
}

bool solveMazeAny(vector<string>& theMaze) { //Find any solution
    int x = -1, y = -1;
    findStart(theMaze, x, y);
    bool found = makeAMove(theMaze, x, y);
    printMaze(theMaze);
    return found;
}

// --- Your implementations below ---

vector<vector<int>> buildDistanceMap(const vector<string>& theMaze) {  // Build a distance map
    int R = theMaze.size(), C = theMaze[0].size();
    vector<vector<int>> dist(R, vector<int>(C, -1));
//you need to know the BFS distance from 'S' to every reachable cell. Implement this function to
//perform a BFS from the starting square and return a 2D grid of distances:
    // Find start
    int sr = -1; int sc = -1;
    bool found = false;
        for (int r = 0; r < R && !found; r++)
            for (int c = 0; c < C && !found; c++)
                if (theMaze[r][c] == 'S') {
                    sr = r; sc = c; found = true;
                }
                    if (!found) return dist ;

    //seed BFS
    queue<pair<int, int>> q;
    dist[sr][sc] = 0;
    q.push({sr, sc});

    //loop
    const int dr[]{0,0,1,-1};
    const int dc[]{1,-1,0,0};

    while (!q.empty()) {
        auto [r,c] = q.front(); q.pop();
        for (int d =0; d < 4; d++) {
            int nr = r + dr[d];
            int nc = c + dc[d];
            if ( nr >= 0 && nr < R && nc >= 0 && nc < C
                && theMaze[nr][nc] != '+'
                && dist[nr][nc] == -1) {
                dist[nr][nc] = dist[r][c]+1;
                q.push({nr, nc});
            }

        }

    }
    return dist;
}
 //or should I be returning false instead of distance ?


bool solveMazeShortest(vector<string>& theMaze) {// Find shortest solution
    int R = theMaze.size(), C = theMaze[0].size();

    // Distance Map
    auto dist = buildDistanceMap(theMaze);

    // find the border cell w/ smallest dist
    int bestDist = INT_MAX, exitR = -1, exitC = -1;
    for (int r = 0; r < R ; r++) {
        for (int c = 0; c < C ; c++) {
            bool onEdge = (r == 0 || r == R-1|| c==0 || c==C-1);
            bool reachable =( dist [r][c] >= 0);
            bool notStart = (theMaze[r][c] != 'S');
            if (onEdge && reachable && notStart && dist[r][c] < bestDist) {
                bestDist = dist[r][c];
                exitR = r;
                exitC = c;
            }
        }
    }
    if (exitR == -1) return false;
 // walk backwards
    const int dr[]{0,0,1,-1};
    const int dc[]{1,-1,0,0};

    int r = exitR, c = exitC;
    while (dist[r][c] != 0) {
        theMaze[r][c] = 'X';
        for (int d =0; d < 4; d++) {
            int nr = r + dr[d];
            int nc = c + dc[d];
            if ( nr >= 0 && nr < R && nc >= 0 && nc < C && dist[nr][nc] == dist[r][c] -1) {
                r = nr;
                c = nc;
                break;
            }
        }
    }
    theMaze[r][c] = 'X';

    return true;
}
