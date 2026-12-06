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

  int Part01 = 0;
  if (y - 1 >= 0) {
    Part01 = F(x, y - 1) % mod;
  }

  int Part02 = F(x - 1, y) % mod;

  int Part03 = 0;
  if (y - a[x] - 1 >= 0) {
    Part03 = F(x - 1, y - a[x] - 1) % mod;
  }

  return (dp[x][y] = (Part01 + Part02 - Part03 + mod) % mod);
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
