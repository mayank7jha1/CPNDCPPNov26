#include <climits>
#include <cstdint>
#include <cstring>
#include <iostream>
using namespace std;
#define int long long
const int N = 1e5 + 3;
int n, m;
int a[N]{};
int freq[101]{};

int32_t main() {
  cin >> n >> m;
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }

  int TimeConsumed = 0;
  for (int i = 0; i < n; i++) {
    int ET = TimeConsumed - m + a[i];
    int sr = 0;

    if (ET > 0) {
      // I need to fail some students and I will start from the maximum time
      // consuming students.

      for (int j = 100; j >= 0; j--) {
        // Current Time : j :
        // How many students are there who take j time till now : freq[j]:
        // Lets find out the total contribution of the jth time consuming
        // students.
        int contribution = j * freq[j];

        if (ET <= contribution) {
          // Students Removed will be ceil of (ET/j):
          sr += (ET + j - 1) / j;
          break;
        }

        // Remove All the j time vale students:
        sr += freq[j];
        ET -= contribution;
      }
    }

    TimeConsumed += a[i];
    freq[a[i]]++;
    cout << sr << " ";
  }

  return 0;
}
