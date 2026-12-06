#include <climits>
#include <cstdint>
#include <cstring>
#include <iostream>
using namespace std;
#define mod 1000000007
#define int long long

int t, k;
int dp[100001]{};

// Time Complexity : 10^5+10^5+10^5*1 = 3*10^5
// Space Complexity : 10^5

// dp[x] : Total ways to eat x flowers.
// pre[x] : Total ways to eat flowers from 0 to x.
// dp[3] = 3, k = 2 (RRR,WWR,RWW)
// pre[3] = 1(R) + 2(RR,WW) + 3(RRR,WWR,RWW) = 6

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

int32_t main() {
  cin >> t >> k;
  memset(dp, -1, sizeof(dp));

  F(100001);
  // Now I take prefix of dp :

  int pre[100001]{};
  pre[0] = dp[0];

  for (int i = 1; i <= 100001; i++) {
    pre[i] = pre[i - 1] + dp[i];
  }

  while (t--) {
    int a, b;
    cin >> a >> b;

    // Sum [a,b] = pre[b] - pre[a-1]
    cout << pre[b] - pre[a - 1] << endl;
  }

  return 0;
}
