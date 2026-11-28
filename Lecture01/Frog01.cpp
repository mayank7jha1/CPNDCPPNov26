#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
const int N = 1e5 + 3;
int n;
// Direct List Initialisation :
int height[N]{}; // You have initialised every bucket of this array with 0.

// F(x) : Minimum Cost from xth stone to 1st stone.
// Time Complexity : No of States * Transition Time

// Time Complexity  : (DP) : No of Unique States * Transition Time
// 10^5*1 = ~10^5
// 1 sec  : 10^9 computations :
// 1 sec : 10^8 computations (Algo)
int dp[N]{};

// Recursion + Memoisation : Top Down Dp:
int F(int x) {
  // Stopping Point:
  // Current State : F(x):
  if (x == 1) {
    // Current State : F(1): 0
    return 0;
  }

  if (x < 1) {
    // Current State : F(0) = 1e8
    return 1e8;
  }

  // Current State : F(x):
  // We are at the xth stone:

  // I am taking one kadam ka jump from the xth stone.
  int Op1 = abs(height[x] - height[x - 1]) + F(x - 1);

  // I am taking two kadam ka jump from the xth stone.
  int Op2 = abs(height[x] - height[x - 2]) + F(x - 2);

  // Current State : F(x)
  int ans = min(Op1, Op2);

  return ans;
}

int F1(int x) {
  // Stopping Point:
  // Current State : F(x):
  if (x == 1) {
    // Current State : F(1): 0
    return 0;
  }

  // Current State : F(x):
  // We are at the xth stone:

  // Check before calculating the current state:
  if (dp[x] != -1) {
    // This state has occurred previously and hence we don't need to compute its
    // answer.
    return dp[x];
  }

  // I am taking one kadam ka jump from the xth stone.
  int Op1 = abs(height[x] - height[x - 1]) + F1(x - 1);

  // I am taking two kadam ka jump from the xth stone.
  int Op2 = 1e8;

  if (x - 2 >= 1) {
    Op2 = abs(height[x] - height[x - 2]) + F1(x - 2);
  }
  // Current State : F(x)
  int ans = min(Op1, Op2);

  return (dp[x] = ans);
}

int main() {
  cin >> n;
  for (int i = 1; i <= n; i++) {
    cin >> height[i];
  }

  // Initialise the dp array with a value that can never become the answer.
  memset(dp, -1, sizeof(dp));

  // for (int i = 0; i <= N; i++) {
  //   dp[i] = -1;
  // }

  // Recursion From Back:
  // Starting Point:
  int ans = F(n);
  cout << ans << endl;

  // Starting Point:
  int ans2 = F1(n);
  cout << ans2 << endl;

  cout << dp[1] << endl;
  cout << "-----------------------------" << endl;
  for (int i = 0; i <= n; i++) {
    cout << dp[i] << " ";
  }

  cout << endl << "---------------------------------------" << endl;

  int dp2[N]{};
  dp2[0] = 1e8;
  dp2[1] = 0;

  for (int x = 2; x <= n; x++) {
    // Current State : F(x)

    // I am taking one kadam ka jump from the xth stone.
    int Op1 = abs(height[x] - height[x - 1]) + dp2[x - 1];

    // I am taking two kadam ka jump from the xth stone.
    int Op2 = 1e8;

    if (x - 2 >= 1) {
      Op2 = abs(height[x] - height[x - 2]) + dp2[x - 2];
    }
    // Current State : F(x)
    int ans = min(Op1, Op2);

    dp2[x] = ans;
  }

  cout << dp2[n] << endl;

  return 0;
}
