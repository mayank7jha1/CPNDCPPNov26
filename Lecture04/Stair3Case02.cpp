#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
#define int long long

// F(x) : Minimum Step from 0th stone to xth stone.

int F(int x, int *value, int *visited, int n) {
  // Stopping Point:
  if (x == n) {
    return 0;
  }

  // This is an unvisited State:
  visited[x] = 1; // Mark it as visited.

  // Current State : F(x,count):

  int Op1 = 1e9, Op2 = 1e9;

  // When you take one step jump:
  if (x + 1 <= n and visited[x + 1] == 0) {
    Op1 = 1 + F(x + 1, value, visited, n);
  }

  // When you take value step jump:
  if (x + value[x] <= n and x + value[x] >= 0 and visited[x + value[x]] == 0) {
    Op2 = 1 + F(x + value[x], value, visited, n);
  }

  int ans = min(Op1, Op2);

  visited[x] = 0; // Backtracking
  return ans;
}

int32_t main() {
  int t;
  cin >> t;
  while (t--) {

    int n;
    cin >> n;
    int value[n]{};
    int visited[n + 1]{};
    for (int i = 0; i < n; i++) {
      cin >> value[i];
    }

    // Recursion From Front:
    // Starting Point:
    int ans = F(0, value, visited, n);

    if (ans >= 1e8) {
      cout << -1 << endl;
    } else {
      cout << ans << endl;
    }
  }

  return 0;
}
