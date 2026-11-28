#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
#define int long long
const int N = 1003;
int calorie[N][N]{};
int dp[N][N]{};
int dp1[N][N]{}; // Maximum Calorie from 1,1 to x,y.

// F(x,y) : Maximum Calorie from 1,1 to x,y.

int F(int x, int y) {
  // Stopping Point:
  if (x == 1 and y == 1) {
    // Current State : F(1,1) :
    return calorie[x][y];
  }

  if (x == 1) {
    // Current State : F(1,y) : F(1,y-1) + Calorie[x][y]
    return (F(x, y - 1) + calorie[x][y]);
  }

  if (y == 1) {
    // Current State : F(x,1) : F(x-1,1) + calorie[x][y];
    return (F(x - 1, y) + calorie[x][y]);
  }

  if (dp[x][y] != -1) {
    return dp[x][y];
  }

  // I have reached this x,y from above.
  int Op1 = F(x - 1, y) + calorie[x][y];

  // I have reached this x,y from left.
  int Op2 = F(x, y - 1) + calorie[x][y];

  int ans = max(Op1, Op2);
  return (dp[x][y] = ans);
}

int32_t main() {

  int n, m;
  cin >> n >> m;

  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= m; j++) {
      cin >> calorie[i][j];
    }
  }

  memset(dp, -1, sizeof(dp));

  // Recursion From back :
  // Starting Point:
  int ans = F(n, m);
  cout << ans << endl << "-------------------------" << endl;

  for (int x = 1; x <= n; x++) {
    for (int y = 1; y <= m; y++) {
      if (x == 1 and y == 1) {
        dp[x][y] = calorie[x][y];
        continue;
      }

      if (x == 1) {
        dp[x][y] = dp[x][y - 1] + calorie[x][y];
        continue;
      }

      if (y == 1) {
        dp[x][y] = dp[x - 1][y] + calorie[x][y];
        continue;
      }

      dp[x][y] = max(dp[x - 1][y], dp[x][y - 1]) + calorie[x][y];
    }
  }

  return 0;
}
