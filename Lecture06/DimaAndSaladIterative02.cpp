#include <climits>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <ratio>
using namespace std;
int n, k;
int taste[101]{};
int calorie[101]{};

int dp[101][200001]{};
const int OFF = 100001;
const int Usum = 200001;

// dp[x][y] : F(x-1,y-OFF);
//

int main() {

  cin >> n >> k;

  for (int i = 0; i < n; i++) {
    cin >> taste[i];
  }

  for (int i = 0; i < n; i++) {
    cin >> calorie[i];
  }

  // Base Condition:
  //  dp[0][OFF] = F(-1,0) : 0
  //  dp[0][y] = F(-1,y-OFF) : -1e8 //y can go from 0 to 2*10^5.

  for (int y = 0; y < Usum; y++) {
    dp[0][y] = -1e8;
  }
  dp[0][OFF] = 0;

  // dp[x][y] = F(x-1,y-OFF) : Abhi aap x-1 th index vale fruit pat ho.
  // x --->[1,101]
  // y --->[0,Usum]

  for (int x = 1; x <= n; x++) {
    // Current I am at x-1th fruit.
    // Contribution of the current Fruit :
    int contribution = taste[x - 1] - (k * calorie[x - 1]);

    for (int y = 0; y < Usum; y++) {

      // Current State : dp[x][y] = F(x-1,y-OFF):
      // You are taking the current fruit:
      int Op1 = -1e8;

      if (y + contribution >= 0 and y + contribution < Usum) {
        Op1 = taste[x - 1] + dp[x - 1][y + contribution];
      }

      // You are not taking this current fruit:
      int Op2 = 0 + dp[x - 1][y];

      // Current State : F(x,s):
      int ans = max(Op1, Op2);

      dp[x][y] = ans;
    }
  }

  // Iteration From Front : Recursion From Back:
  // You had to print : F(n-1,0)

  if (dp[n][OFF] <= 0) {
    cout << -1 << endl;
  } else {
    cout << dp[n][OFF] << endl;
  }

  return 0;
}
