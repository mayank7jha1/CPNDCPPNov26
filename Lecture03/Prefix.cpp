#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
const int N = 1003;
int calorie[N][N]{};
int dp[N][N]{};

int main() {
  int n, m;
  cin >> n >> m;

  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= m; j++) {
      cin >> calorie[i][j];
    }
  }

  // for (int i = 1; i <= n; i++) {
  //   for (int j = 1; j <= m; j++) {
  //     dp[i][j] = dp[i - 1][j] + dp[i][j - 1] + calorie[i][j] - dp[i - 1][j -
  //     1];
  //   }
  // }

  // Row Wise Resolution :
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= m; j++) {
      dp[i][j] = dp[i][j - 1] + calorie[i][j];
    }
  }

  for (int j = 1; j <= m; j++) {
    for (int i = 1; i <= n; i++) {
      dp[i][j] = dp[i - 1][j] + dp[i][j];
    }
  }

  return 0;
}
