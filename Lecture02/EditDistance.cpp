#include <algorithm>
#include <climits>
#include <cstring>
#include <iostream>

using namespace std;

// Time Complexity : No of Unique States * Transition Time :
// 501*501* constant: ~2500 : 1 seconds  : 10^9 (Poore Program)
// Algo : 10^8 : 1 sec
// Space Complexity : 501*501
class Solution {
public:
  string s, t;
  int dp[501][501]{};
  // dp[x][y] : F(x,y) : Minimum Operations from x to 0 and y to 0 int string s
  // and t respectively.

  int F(int x, int y) {
    // Current State : F(x,y):
    // Stopping Point:
    if (x == -1 and y >= 0) {
      // Current State : F(-1,y) : y+1
      return y + 1;
    }

    if (y == -1 and x >= 0) {
      // Current State : F(x,-1) : x+1
      return x + 1;
    }

    if (x == -1 and y == -1) {
      // Current State : F(-1,-1) : 0
      return 0;
    }

    // Current State : F(x,y):

    if (dp[x][y] != -1) {
      // Current State : F(x,y) : Dp[x][y]
      return dp[x][y];
    }

    // You are at the xth index in s string and yth index in t string
    if (s[x] == t[y]) {
      int ans = F(x - 1, y - 1);
      return (dp[x][y] = ans);
    }

    // Current State : F(x,y)
    //  s[x]!=t[y]

    int Op1 = F(x, y - 1);     // Insertion
    int Op2 = F(x - 1, y);     // Deletion
    int Op3 = F(x - 1, y - 1); // Replace

    // Current State : F(x,y);
    int ans = 1 + min({Op1, Op2, Op3});

    return (dp[x][y] = ans);
  }

  int minDistance(string str, string tpr) {
    int n = str.length();
    int m = tpr.length();

    s = str;
    t = tpr;

    memset(dp, -1, sizeof(dp));

    // Recursion From Back:
    // Starting Point:
    int ans = F(n - 1, m - 1);
    return ans;

    cout << endl << "------------------------------" << endl;
    // Direct List Initialisation: Value Initialisation
    int dp2[501][501]{};
    // dp2[x][y] =  Minimum Operations to convert s[x-1,0] to t[y-1,0].

    for (int x = 0; x <= n; x++) {
      for (int y = 0; y <= m; y++) {

        // Current State : dp[x][y] : F(x-1,y-1) :

        if (x == 0) {
          // dp[0][y] : F(-1,y-1) :
          dp[x][y] = y;
        } else if (y == 0) {
          // dp[x][0] : F(x-1,-1) :
          dp[x][y] = x;
        } else if (s[x - 1] == t[y - 1]) {
          // Current State : dp[x][y] : F(x-1,y-1)
          //  s[x-1] is equal to t[y-1]
          //  F(x-2,y-2) which is stored in dp[x-1][y-1].
          int ans = dp[x - 1][y - 1];
          return (dp[x][y] = ans);
        } else {
          // Current State : Dp[x][y]
          //  s[x-1]!=t[y-1]

          int Op1 = dp[x][y - 1];     // Insertion
          int Op2 = dp[x - 1][y];     // Deletion
          int Op3 = dp[x - 1][y - 1]; // Replace

          // Current State : F(x,y);
          int ans = 1 + min({Op1, Op2, Op3});
          return (dp[x][y] = ans);
        }
      }
    }

    // Final State : F(n-1,m-1) : dp[n][m]
    cout << dp[n][m] << endl;
  }
};

int main() {
  string s, t;
  cin >> s >> t;
  Solution st;
  cout << st.minDistance(s, t) << endl;

  return 0;
}
