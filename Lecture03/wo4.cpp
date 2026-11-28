#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
#define int long long
const int N = 1003;
int calorie[N][N]{};
int dp4[N][N]{}; // Maximum Calorie from 1,m to x,y.

int32_t main() {

  int n, m;
  cin >> n >> m;

  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= m; j++) {
      cin >> calorie[i][j];
    }
  }

  for (int x = 1; x <= 1; x++) {
    for (int y = m; y >= 1; y--) {
      if (x == 1 and y == m) {
        dp4[x][y] = calorie[x][y];
        continue;
      }

      if (x == 1) {
        dp4[x][y] = dp4[x][y + 1] + calorie[x][y];
        continue;
      }

      if (y == m) {
        dp4[x][y] = dp4[x - 1][y] + calorie[x][y];
        continue;
      }

      dp4[x][y] = max(dp4[x - 1][y], dp4[x][y - 1]) + calorie[x][y];
    }
  }

  return 0;
}
