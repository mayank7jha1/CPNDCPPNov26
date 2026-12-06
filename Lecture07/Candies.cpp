#include <climits>
#include <cstdint>
#include <cstring>
#include <iostream>
using namespace std;
#define int long long
#define mod 1000000007
const int N = 1e5 + 2;
int n, k;
int a[N]{};

// F(x,y) : Total Number of ways to distribute y candies amoung x children.
// dp[x][y] = F(x,y):

int dp[101][N]{};

// Computation : Time Complexity : No of Unique States * Transition Time :
// 101*10^5*10^5 = 10^12
// Space Complexity : No of Unique States  : 101*10^5

// Idea to Transition Time : Imagine for the current state except for the
// current state you know the answer for every state now in what computation you
// are able to compute the current state.

int F(int x, int y) {
  // Stopping Point :
  if (x == 1) {
    if (y <= a[1]) {
      return 1;
    } else {
      return 0;
    }
  }

  if (dp[x][y] != -1) {
    return dp[x][y];
  }

  // Current State : F(x,y) :
  int ans = 0;
  int MaximumCandyICanHave = min(y, a[x]);

  for (int i = 0; i <= MaximumCandyICanHave; i++) {
    ans += (F(x - 1, y - i) % mod);
    ans %= mod;
  }

  return (dp[x][y] = ans);
}

int32_t main() {
  cin >> n >> k;
  for (int i = 1; i <= n; i++) {
    cin >> a[i];
  }

  memset(dp, -1, sizeof(dp));

  // Recursion From Back :
  // Starting Point :
  int ans = F(n, k);
  cout << ans << endl;

  return 0;
}
