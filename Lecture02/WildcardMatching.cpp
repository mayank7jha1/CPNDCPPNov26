

#include <climits>
#include <cstring>
#include <iostream>
using namespace std;

class Solution {
public:
  string s, p;

  // F(x,y) : Am I able to match string 1 from x to 0 and string 2 from y to 0.
  // dp[x][y] = F(x,y) :

  int dp[2001][2001]{};

  bool F(int x, int y) {
    // Stopping Point:
    // Both the strings are empty:
    if (x < 0 and y < 0) {
      // Current State : F(-1,-1):
      return 1;
    }

    // Pattern is empty:
    if (y < 0 and x >= 0) {
      return 0;
    }

    // Input String is empty:
    if (x < 0 and y >= 0) {
      if (p[y] != '*') {
        return 0;
      }
      return F(x, y - 1);

      // while (y >= 0) {
      //   if (p[y] != '*') {
      //     return 0;
      //   }
      //   y--;
      // }
      // return 1;
    }

    // Current State : F(x,y):
    if (dp[x][y] != -1) {
      return dp[x][y];
    }

    if (s[x] == p[y] or p[y] == '?') {
      // Current State : F(x,y):
      return dp[x][y] = F(x - 1, y - 1);
    }

    if (p[y] == '*') {
      // Current State : F(x,y):

      //* has replaced itself with empty sequence.
      bool Op1 = F(x, y - 1);

      //* has repaced itself with onecharacter + *.
      bool Op2 = F(x - 1, y);

      bool ans = (Op1 or Op2);
      return dp[x][y] = ans;
    }

    return dp[x][y] = 0;
  }

  bool isMatch(string str, string ptr) {
    int n = str.length();
    int m = ptr.length();

    s = str;
    p = ptr;

    memset(dp, -1, sizeof(dp));

    // Recursion From Back:
    // Starting Point:
    return F(n - 1, m - 1);

    cout << endl << "---------------------------" << endl;

    // dp2[x][y]: F(x-1,y-1) : Am I able to match string s from x-1 to 0 and
    // string p from y-1 to 0.

    int dp2[2001][2001]{};

    // Both the strings are empty:
    dp2[0][0] = 1; // F(-1,-1)

    // Pattern is empty:
    // F(something,-1): dp[something][0]:

    // Input String is Empty:
    //  dp[0][something] : F(-1,something):
    for (int x = 1; x <= n; x++) {
      dp2[x][0] = 0;
    }

    // Input String is empty:
    for (int y = 1; y <= m; y++) {
      // dp[0][y] :
      if (p[y - 1] == '*') {
        dp2[0][y] = dp2[0][y - 1];
      }
    }

    for (int x = 1; x <= n; x++) {
      for (int y = 1; y <= m; y++) {
        // Current State: dp[x][y] : F(x-1,y-1);
        if (s[x - 1] == p[y - 1] or p[y - 1] == '?') {
          dp2[x][y] = dp2[x - 1][y - 1];
        }

        if (p[y - 1] == '*') {

          //* has replaced itself with empty sequence.
          bool Op1 = dp2[x][y - 1];
          //* has repaced itself with onecharacter + *.
          bool Op2 = dp2[x - 1][y];

          bool ans = (Op1 or Op2);
          return dp2[x][y] = ans;
        }

        dp2[x][y] = 0;
      }
    }

    cout << dp[n][m] << endl;
  }
};

int main() {
  string s, t;
  cin >> s >> t;
  Solution st;
  cout << st.isMatch(s, t) << endl;

  return 0;
}
