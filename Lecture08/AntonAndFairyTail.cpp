#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
#define int long long

int32_t main() {
  int n, m;
  cin >> n >> m;

  if (n <= m) {
    cout << n << endl;
    return 0; // Stop the program.
  }

  // Idea : Go to every day and find out if we are able to empty barn on that
  // day or not.

  int day = 1;
  int BG = n; // Morning:

  while (BG > 0) {
    // Evening :
    BG -= day;
    if (BG <= 0) {
      break;
    }

    // Morning:
    day++;
    BG += m;
    if (BG > n) {
      BG = n;
    }
  }

  cout << day << endl;

  return 0;
}
