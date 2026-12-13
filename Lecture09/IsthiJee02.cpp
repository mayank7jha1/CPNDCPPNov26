#include <climits>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <math.h>
using namespace std;
#define int double
#define PI 3.1415926

int F(int x, int b, int c) { return (((x * x) + (b * x) + c) / sin(x)); }

int F1(int x, int b, int c) {
  return (((2 * x) + b) * sin(x) - cos(x) * ((x * x) + (b * x) + c));
}

// This is using Binary Search:
int IsthisJee(int b, int c) {
  int s = 0, e = PI / 2;
  int count = 0;
  int ans = 0;

  while (s <= e) {
    int mid = (s + e) / 2;

    if (F1(mid, b, c) > 0) {
      ans = mid;
      e = mid;
    } else {
      ans = mid;
      s = mid;
    }

    count++;
    if (count > 100) {
      break;
    }
  }

  return ans;
}

// This is using Ternary Search:
int IsthisJee02(int b, int c) {
  int s = 0, e = PI / 2;
  int ans = 0;

  while ((e - s) > 1e-6) {
    int m1 = s + (e - s) / 3;
    int m2 = e - (e - s) / 3;

    if (F(m1, b, c) > F(m2, b, c)) {
      s = m1;
      ans = m2;
    } else if (F(m1, b, c) < F(m2, b, c)) {
      e = m2;
      ans = m1;
    } else {
      s = m1, e = m2;
      ans = m1;
    }
  }

  return ans;
}


int32_t main() {

  int t;
  cin >> t;
  while (t--) {
    int b, c;
    cin >> b >> c;
    double ans = IsthisJee(b, c); // this ans is the value of x where
                                  // you the minimum f(x).
    cout << fixed << setprecision(10) << F(ans, b, c) << endl;

    double ans1 = IsthisJee02(b, c);
    cout << fixed << setprecision(10) << F(ans1, b, c) << endl;
  }

  return 0;
}
