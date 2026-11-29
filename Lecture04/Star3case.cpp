#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
#define int long long

// F(x) : Minimum Step from 0th stone to xth stone.
// F(x,count) : Steps you have taken till xth stone from 0th stone is count.

int ans =
    INT_MAX; // Minimum Steps from 0th stair to nth stair across all the paths.

void F(int x, int count, int *value, int *visited, int n) {
  // Stopping Point:
  if (x == n) {
    ans = min(ans, count);
    return;
  }

  // Current State : F(x,count):
  // if (visited[x] == 1) {
  //   // This is an visited State:
  //   return;
  // }

  // This is an unvisited State:
  visited[x] = 1; // Mark it as visited.

  // Current State : F(x,count):

  // When you take one step jump:
  if (x + 1 <= n and visited[x + 1] == 0) {
    F(x + 1, count + 1, value, visited, n);
  }

  // When you take value step jump:
  if (x + value[x] <= n and x + value[x] >= 0 and visited[x + value[x]] == 0) {
    F(x + value[x], count + 1, value, visited, n);
  }

  // If I am here : Current State : F(x,count) :
  // Now I have the answer for the current state:
  // You just have to return to the previous stair.
  // Make sure to mark this state as unvisited as you would want to revisit this
  // state from a different path.

  visited[x] = 0; // Backtracking
  return;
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

    ans = INT_MAX;

    // Recursion From Front:
    // Starting Point:
    F(0, 0, value, visited, n);

    if (ans == INT_MAX) {
      cout << -1 << endl;
    } else {
      cout << ans << endl;
    }
  }

  return 0;
}
