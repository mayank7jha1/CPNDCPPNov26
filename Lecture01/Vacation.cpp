#include <algorithm>
#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
const int N = 1e5 + 2;
int n;
int a[N]{}, b[N]{}, c[N]{};
int dp[N][4]{};

// F(n,x) : Maximum happiness from nth day to 1st day while performing
// activity x on the nth day.
// Computations : ~ (1e5*4)*1
// Space Complexity : ~1e5*4

int F(int x, int y) {
  // Current State : F(x,y)
  if (x == 0) {
    // Current State : F(0,y) : 0
    return 0;
  }

  // Current State : F(x,y):
  // Day is xth and activity is y.

  if (dp[x][y] != -1) {
    return dp[x][y];
  }

  int Op1 = 0, Op2 = 0, Op3 = 0;

  if (y == 1) {
    Op1 = a[x] + max(F(x - 1, 2), F(x - 1, 3));
  }

  if (y == 2) {
    Op1 = b[x] + max(F(x - 1, 1), F(x - 1, 3));
  }

  if (y == 3) {
    Op1 = c[x] + max(F(x - 1, 1), F(x - 1, 2));
  }

  // Current State :F(x,y):
  int ans = max({Op1, Op2, Op3});

  return (dp[x][y] = ans);
}

int main() {
  cin >> n;
  for (int i = 1; i <= n; i++) {
    cin >> a[i] >> b[i] >> c[i];
  }

  memset(dp, -1, sizeof(dp));

  // Recursion from Back:
  // Starting Point:

  // Maximum happiness from nth day to 1st day while performing activity a on
  // the nth day.
  int Op1 = F(n, 1);

  // Maximum happiness from nth day to 1st day while performing activity b on
  // the nth day.
  int Op2 = F(n, 2);

  // Maximum happiness from nth day to 1st day while performing activity c on
  // the nth day.
  int Op3 = F(n, 3);

  // cout << max(Op1, max(Op2, Op3)) << endl;
  cout << max({Op1, Op2, Op3}) << endl;

  cout << endl << "------------------------" << endl;
  int dp2[N][4]{};
  dp2[1][1] = a[1];
  dp2[1][2] = b[1];
  dp2[1][3] = c[1];

  for (int x = 2; x <= n; x++) {
    dp2[x][1] = a[x] + max(dp2[x - 1][2], dp2[x - 1][3]);
    dp2[x][2] = b[x] + max(dp2[x - 1][1], dp2[x - 1][3]);
    dp2[x][3] = c[x] + max(dp2[x - 1][1], dp2[x - 1][2]);
  }

  cout << max({dp2[n][1], dp2[n][2], dp2[n][3]}) << endl;

  return 0;
}
