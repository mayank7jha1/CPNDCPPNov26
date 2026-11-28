#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
#define int long long
const int N = 1003;
int calorie[N][N]{};
int dp1[N][N]{}; // Maximum Calorie from 1,1 to x,y.
int dp2[N][N]{}; // Maximum Calorie from n,m to 1,1.
int dp3[N][N]{}; // Maximum Calorie from n,1 to x,y.
int dp4[N][N]{}; // Maximum Calorie from 1,m to x,y.

int32_t main() {

  int n, m;
  cin >> n >> m;

  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= m; j++) {
      cin >> calorie[i][j];
    }
  }

  for (int x = 1; x <= n; x++) {
    for (int y = 1; y <= m; y++) {
      if (x == 1 and y == 1) {
        dp1[x][y] = calorie[x][y];
        continue;
      }

      if (x == 1) {
        dp1[x][y] = dp1[x][y - 1] + calorie[x][y];
        continue;
      }

      if (y == 1) {
        dp1[x][y] = dp1[x - 1][y] + calorie[x][y];
        continue;
      }

      dp1[x][y] = max(dp1[x - 1][y], dp1[x][y - 1]) + calorie[x][y];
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

  // Idea : Go to every Potential Box that can be the common point and find the
  // maximum calorie with respect to that box and across all such potential
  // boxes find the maximum.

  int ans = INT_MIN; // Across all the x,y maximum path calorie.

  for (int x = 2; x < n; x++) {
    for (int y = 2; y < m; y++) {
      // Common Point : x,y:
      int value = INT_MIN; // Across the current point x,y maximum calorie.
      int Op1 = dp1[x - 1][y] + dp2[x + 1][y] + dp3[x][y - 1] + dp4[x][y + 1];
      int Op2 = dp1[x][y - 1] + dp2[x][y + 1] + dp3[x + 1][y] + dp4[x - 1][y];
      value = max(Op1, Op2);

      ans = max(ans, value);
    }
  }

  cout << ans << endl;

  return 0;
}
