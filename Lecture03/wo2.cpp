#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
#define int long long
const int N = 1003;
int calorie[N][N]{};
int dp2[N][N]{}; // Maximum Calorie from n,m to 1,1.

int32_t main() {

  int n, m;
  cin >> n >> m;

  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= m; j++) {
      cin >> calorie[i][j];
    }
  }

  for (int x = n; x >= 1; x--) {
    for (int y = m; y >= 1; y--) {
      if (x == n and y == m) {
        dp2[x][y] = calorie[x][y];
        continue;
      }

      if (x == n) {
        dp2[x][y] = dp2[x][y + 1] + calorie[x][y];
        continue;
      }

      if (y == m) {
        dp2[x][y] = dp2[x + 1][y] + calorie[x][y];
        continue;
      }

      dp2[x][y] = max(dp2[x + 1][y], dp2[x][y + 1]) + calorie[x][y];
    }
  }

  return 0;
}
