#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
#define int long long
#define mod 1000000007
const int N = 102;
int h, w;
char grid[N][N]{};
int dp1[N][N]{};
int dp2[N][N]{};
int dp3[N][N]{};

// dp1[x][y] : F(x,y) : Top Down Dp : Total ways from x,y to 0,0.
// dp2[x][y] : F(x,y) : Bottom Up Dp: Total ways from x,y to 0,0.
// dp3[x][y] : F(x-1,y-1) : Bottom Up Dp: Total ways from x-1,y-1 to 0,0.

int F(int x, int y) {
  // Current State:
  if (x < 0 or y < 0 or grid[x][y] == '#') {
    return 0;
  }

  if (x == 0 and y == 0) {
    // F(0,0) : 1
    return 1;
  }

  if (dp1[x][y] != -1) {
    return dp1[x][y];
  }

  // Current State: F(x,y):
  int Op1 = F(x - 1, y) % mod; // I have Come to this box from the box above.
  int Op2 = F(x, y - 1) % mod; // I have come to this box from the box left.

  return dp1[x][y] = (Op1 + Op2) % mod;
}

int32_t main() {
  cin >> h >> w;
  for (int i = 0; i < h; i++) {
    for (int j = 0; j < w; j++) {
      cin >> grid[i][j];
    }
  }
  memset(dp1, -1, sizeof(dp1));

  // Recursion From Back:
  // Starting Point:
  int ans = F(h - 1, w - 1);
  cout << ans << endl;
  cout << "--------------------------------" << endl;

  dp2[0][0] = 1;
  for (int x = 0; x < h; x++) {
    for (int y = 0; y < w; y++) {
      // Current State: F(x,y) : dp[x][y]:

      int Op1 = 0, Op2 = 0;

      if (grid[x][y] == '#' or (x == 0 and y == 0)) {
        continue;
      }

      if (x > 0) {
        Op1 = dp2[x - 1][y] % mod;
      }

      if (y > 0) {
        Op2 = dp2[x][y - 1] % mod;
      }

      // Current State : dp2[x][y] = F(x,y) :
      int ans = (Op1 + Op2) % mod;
      dp2[x][y] = ans;
    }
  }
  cout << dp2[h - 1][w - 1] << endl << "-----------------------------" << endl;

  dp3[1][1] = 1;
  for (int x = 1; x <= h; x++) {
    for (int y = 1; y <= w; y++) {
      // Current State: F(x-1,y-1) : dp[x][y]:
      //
      if (grid[x - 1][y - 1] == '#' or (x == 1 and y == 1)) {
        continue;
      }

      int Op1 = dp3[x - 1][y] % mod;
      int Op2 = dp3[x][y - 1] % mod;

      // Current State : dp2[x][y] = F(x,y) :
      int ans = (Op1 + Op2) % mod;
      dp3[x][y] = ans;
    }
  }

  cout << dp3[h][w] << endl << "-----------------------------" << endl;

  return 0;
}
