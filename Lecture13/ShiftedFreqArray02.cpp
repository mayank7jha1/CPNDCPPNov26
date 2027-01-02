#include <climits>
#include <cstring>
#include <iostream>
using namespace std;

// Let's Say Jo range :[-10^5 ---> 10^ 5].
// Shifted Freq Array.
// os : original scale
// ss : shifted scale
// os-mini = ss
// Counting Sort:
// H.W.
// Stable Counting Sort:
// Stable Sort:

int main() {
  int n;
  cin >> n;

  int a[n];
  int maxi = INT_MIN;
  int mini = INT_MAX;
  for (int i = 0; i < n; i++) {
    cin >> a[i];
    if (a[i] > maxi) {
      maxi = a[i];
    }
    if (a[i] < mini) {
      mini = a[i];
    }
  }

  int freq[maxi - mini + 1]{}; // THis is build on ss.
  for (int i = 0; i < n; i++) {
    int os = a[i];
    int ss = os - mini;
    freq[ss]++;
  }

  for (int i = 0; i < maxi - mini + 1; i++) {
    if (freq[i] > 0) {
      int ss = i;
      int os = ss + mini;

      cout << os << " ---> " << freq[i] << endl;
    }
  }
}
