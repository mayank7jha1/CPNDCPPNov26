#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
int n, h, l, r;
int a[2001];

/*
 * F(x,wt) : Maximum Good sleep from xth index till n-1th index
 * where the current waking time is wt.
 * F(n,wt) = 0
 * F(x,wt) = max(Op1,Op2);
 *
 *  Op1 = Is going to sleep after a[x]th hour from wt is good or bad +
 *        F(x+1,(wt + a[x])%h);
 *
 *  Op2 = Is going to sleep after a[x]-1 hour from wt is good or bad +
 *        F(x+1,(wt + a[x]-1)%h);
 */

int dp[2001][2001]{};

int F(int x, int wt) {
  // Stopping Point:
  if (x == n) {
    // You have completed all the sleeps.
    return 0;
  }

  if (dp[x][wt] != -1) {
    return dp[x][wt];
  }

  // Current State : F(x,wt):

  // I can go to sleep after a[x] hours or a[x]-1 hours from wt.

  // This variable will tell me if  going to sleep after a[x] hours from wt is
  //  good or bad.
  int Op1wt = (wt + a[x]) % h;

  bool IsOp1Good = 0;
  if (Op1wt >= l and Op1wt <= r) {
    IsOp1Good = 1;
  }

  // This variable will tell me if  going to sleep after a[x]-1 hours from wt is
  //  good or bad.
  int Op2wt = (wt + a[x] - 1) % h;

  bool IsOp2Good = 0;
  if (Op2wt >= l and Op2wt <= r) {
    IsOp2Good = 1;
  }

  // Current State : F(x,wt);

  int Op1 = IsOp1Good + F(x + 1, Op1wt);
  int Op2 = IsOp2Good + F(x + 1, Op2wt);

  int ans = max(Op1, Op2);

  return dp[x][wt] = ans;
}

int main() {
  cin >> n >> h >> l >> r;
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }

  memset(dp, -1, sizeof(dp));

  // Recursion From Start :
  //  Starting Point:
  int ans = F(0, 0);
  cout << ans << endl;

  return 0;
}
