#include <algorithm>
#include <climits>
#include <cstring>
#include <iostream>
#include <vector>

using namespace std;

char maze[101][101]{};
bool visited[101][101]{};
int n;

int dx[]{0, 0, 1, -1};
int dy[]{1, -1, 0, 0};
int directionLabel[]{'R', 'L', 'D', 'U'};

vector<string> Allpaths; // Allpaths[i] : String
string
    CurrentPath; // This will tell me about the current path you have travelled.

void F(int x, int y) {

  // Current State : F(x,y);
  if (x == n and y == n) {
    // I am able to reach the end from the current path and hence I have found a
    // path, I will push it in the all path vector.
    // My Current path is stored in variable CurrentPath.

    Allpaths.push_back(CurrentPath);
    return;
  }

  // I never go to an Visited State:

  // I am at an unvisited State: F(x,y) : You are at the co-ordinates x,y.
  visited[x][y] = 1;

  for (int i = 0; i < 4; i++) {
    // Current Co-ordinates : x,y:
    int nx = x + dx[i];
    int ny = y + dy[i];

    // Always check these are valid or not?
    if (nx >= 1 and nx <= n and ny >= 1 and ny <= n and visited[nx][ny] == 0) {
      CurrentPath.push_back(directionLabel[i]);
      F(nx, ny);

      // If I am standing here :
      CurrentPath.pop_back(); // Backtracking
    }
  }

  // If I am standing here:
  visited[x][y] = 0; // Backtracking
  return;
}

int main() {
  cin >> n;
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= n; j++) {
      cin >> maze[i][j];
      if (maze[i][j] == '0') {
        visited[i][j] = 1;
      }
    }
  }

  // Always check first if the first box and the last box are accessable or not.
  if (maze[1][1] == '0' or maze[n][n] == '0') {
    cout << "";
    return 0;
  }

  // Recursion From Start:
  F(1, 1);

  sort(Allpaths.begin(), Allpaths.end());

  // Print Your answer:
  for (int i = 0; i < Allpaths.size(); i++) {
    cout << Allpaths[i] << " ";
  }

  return 0;
}
