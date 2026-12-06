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
// 101*10^5*2 = 2*10^7
// Space Complexity : No of Unique States  : 101*10^5

// Idea to Transition Time : Imagine for the current state except for the
// current state you know the answer for every state now in what computation you
// are able to compute the current state.

int32_t main() {
  cin >> n >> k;
  for (int i = 1; i <= n; i++) {
    cin >> a[i];
  }

  for (int y = 0; y <= k; y++) {
    // Current State : dp[1][y] = F(1,y) :
    if (y <= a[1]) {
      dp[1][y] = 1;
    } else {
      dp[1][y] = 0;
    }
  }

  for (int x = 2; x <= n; x++) {
    for (int y = 0; y <= k; y++) {
      // Current State : dp[x][y] = F(x,y) :
      int ans = 0;
      int Part01 = 0;
      if (y - 1 >= 0) {
        Part01 = dp[x][y - 1] % mod;
      }

      int Part02 = dp[x - 1][y] % mod;

      int Part03 = 0;
      if (y - a[x] - 1 >= 0) {
        Part03 = dp[x - 1][y - a[x] - 1] % mod;
      }

      ans = ((Part01 + Part02 - Part03 + mod) % mod);
      dp[x][y] = ans;
    }
  }

  cout << dp[n][k] << endl;

  return 0;
}
