#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
#define mod 1000000007

// Mini Version : Given the value n,k , Find out the total ways to eat n
// flowers?
// F(x) : Total ways to eat x flowers.

int n, k;
int dp[100001]{};

// Time Complexity : 10^5 * 1
// Space Complexity : 10^5

int F(int x) {
  // Stopping Point:
  if (x == 0) {
    return 1;
  }

  if (dp[x] != -1) {
    return dp[x];
  }

  // I put red flower in the xth index.
  int Op1 = F(x - 1) % mod;
  int Op2 = 0;
  if (x - k >= 0) {
    Op2 = F(x - k) % mod;
  }

  int ans = Op1 + Op2;
  return dp[x] = (ans % mod);
}

int main() {
  cin >> n >> k;
  memset(dp, -1, sizeof(dp));

  // Starting Point:
  //  Recursion from Back:
  cout << F(n) << endl;

  return 0;
}
