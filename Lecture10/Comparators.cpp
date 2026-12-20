#include <climits>
#include <cstring>
#include <iostream>
using namespace std;

// Comparison Function :
// Comparators:
// 1. Comparators : Can only return true or false.
// 2.

bool Compare(int &x, int &y) {
  if (x > y) {
    return false;
  } else {
    return true;
  }
}

void BubbleSort(int *a, int n) {

  for (int i = 0; i < n - 1; i++) {
    for (int j = 0; j < n - i - 1; j++) {
      if (Compare(a[j], a[j + 1]) == 0) {
        swap(a[j], a[j + 1]);
      }
    }
  }

  return;
}

bool C1(int &x, int &y) {
  // if (x > y) {
  //   return true;
  // } else {
  //   return false;
  // }

  return (x > y);
}

int main() {

  int n;
  cin >> n;
  int a[n]{};
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }

  sort(a, a + n, C1);

  /*
        less<int>
        greater<int>
        less_equal<int>
        greater_equal<int>
   */

  BubbleSort(a, n);

  for (int i = 0; i < n; i++) {
    cout << a[i] << " ";
  }

  return 0;
}
