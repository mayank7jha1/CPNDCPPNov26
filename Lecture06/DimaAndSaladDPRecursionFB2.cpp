#include <climits>
#include <cstring>
#include <iostream>
#include <ratio>
using namespace std;
int n, k;
int taste[101]{};
int calorie[101]{};

// F(x,s) : Maximum taste by choosing some fruits from 0th index to xth
// index, given the sum you need to maintain while choosing some fruits from 0th
// to xth index is s.

// At the end the total sum of the chosen fruits must be exactly 0.
// contribution : taste-k*calorie
//
// F(-1,0) : 0
// F(-1,y) : where y is not equal to zero is : -1e8.
// F(x,s) : max(Op1,Op2);
// int Op1 = taste[x] + F(x-1, s - taste[x]- k * calorie[x]);
// int Op2 = 0 + F(x-1 , s);
//
// dp[x][s] = F(x,s)

int dp[101][200001]{};
const int OFF = 100001;

int F(int x, int s) {
  // Stopping Point:
  if (x == -1) {
    // Saare fruits Dekh liye and kuch choose karliye.
    if (s == 0) {
      return 0; // Sum is zero and this is a valid selection of fruits.
    } else {
      return -1e8; // Invalid Selection.
    }
  }

  if (dp[x][OFF + s] != -1) {
    return dp[x][OFF + s];
  }

  // Current State : F(x,s):
  // You are taking the current fruit:
  int contribution = taste[x] - k * calorie[x];
  
  int Op1 = taste[x] + F(x - 1, s - contribution);

  // You are not taking this current fruit:
  int Op2 = 0 + F(x - 1, s);

  // Current State : F(x,s):
  int ans = max(Op1, Op2);

  return (dp[x][OFF + s] = ans);
}

int main() {

  cin >> n >> k;

  for (int i = 0; i < n; i++) {
    cin >> taste[i];
  }

  for (int i = 0; i < n; i++) {
    cin >> calorie[i];
  }

  memset(dp, -1, sizeof(dp));

  // Recursion From back:
  // Starting Point :
  int ans = F(n - 1, 0);

  if (ans <= 0) {
    cout << -1 << endl;
  } else {
    cout << ans << endl;
  }

  return 0;
}
