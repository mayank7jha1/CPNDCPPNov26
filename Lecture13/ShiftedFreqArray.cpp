#include <climits>
#include <cstring>
#include <iostream>
using namespace std;

// Let's Say Jo range :[-10^5 ---> 10^ 5].
// Shifted Freq Array.
// os : original scale
// ss : shifted scale
// os-mini = ss
int main() {
  int n;
  cin >> n;

  int a[n];
  int maxi = INT_MIN;
  for (int i = 0; i < n; i++) {
    cin >> a[i];
    if (a[i] > maxi) {
      maxi = a[i];
    }
  }

  // Computation : ~maxi and Space : ~maxi
  int freq[maxi + 1]{}; // Limitations : You cannot find freq of elements
                        // greater than 10^9. You cannot create an array greater
                        // than  size 10^9.

  for (int i = 0; i < n; i++) {
    int ce = a[i];
    freq[ce]++;
  }

  for (int i = 0; i < maxi + 1; i++) {
    if (freq[i] > 0) {
      cout << i << " ---> " << freq[i] << endl;
    }
  }

  return 0;
}
