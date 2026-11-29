#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
int n;
int grid[11][11]{};
int TotalBoxes{};
int dx[]{1, 1, -1, -1, 2, 2, -2, -2};
int dy[]{2, -2, 2, -2, 1, -1, 1, -1};

// I am dealing visited vali cheez in grid only as grid[x][y] is 1 then
//  you can go there else you cannot go there.

// F(x,y) : Maximum Number of boxes where the knight is able to travel in a
// single path from x,y.

void Input() {
  cin >> n;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      cin >> grid[i][j];
      if (grid[i][j] == 1) {
        TotalBoxes++;
      }
    }
  }
}

int F(int x, int y) {
  // Current State : F(x,y) : Knight is currently at x,y co-ordinate:
  // There is no Stopping Point .
  // So How are you stopping ? We are stopping when the knight is not able to
  // move further.

  grid[x][y] = 0; // This x,y is now visited.
  int Maxi = 0;   // Across all the paths what is the maximum number of boxes
                // where the knight is able to travel from the current state.

  for (int i = 0; i < 8; i++) {
    // Current Co-ordinate : x,y:
    int nx = x + dx[i];
    int ny = y + dy[i];

    if (nx >= 0 and nx < n and ny >= 0 and ny < n and grid[nx][ny] == 1) {
      int smallAns = F(nx, ny); // Maximum Number of boxes where the knight is
                                // able to travel from nx,ny.

      Maxi = max(Maxi, smallAns);
    }
  }

  // Across all the 8 if valid paths my answer for the current state is stored
  // in Maxi.
  grid[x][y] = 1; // Backtracking

  int final = 1 + Maxi;
  return final;
}

int main() {
  Input();

  if (grid[0][0] == 0) {
    cout << "NO Solution Exists" << endl;
    return 0;
  }

  // Recursion From Front:
  // Starting Point:
  int ans = F(0, 0);
  cout << (TotalBoxes - ans) << endl;

  return 0;
}
