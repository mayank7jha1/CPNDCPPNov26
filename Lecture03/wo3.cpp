#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
#define int long long
const int N = 1003;
int calorie[N][N]{};
int dp3[N][N]{}; // Maximum Calorie from n,1 to x,y.

int32_t main() {

  int n, m;
  cin >> n >> m;

  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= m; j++) {
      cin >> calorie[i][j];
    }
  }

  for (int x = n; x >= 1; x--) {
    for (int y = 1; y <= m; y++) {
      if (x == n and y == 1) {
        dp3[x][y] = calorie[x][y];
        continue;
      }

      if (x == n) {
        dp3[x][y] = dp3[x][y - 1] + calorie[x][y];
        continue;
      }

      if (y == 1) {
        dp3[x][y] = dp3[x + 1][y] + calorie[x][y];
        continue;
      }

      dp3[x][y] = max(dp3[x + 1][y], dp3[x][y - 1]) + calorie[x][y];
    }
  }

  return 0;
}
