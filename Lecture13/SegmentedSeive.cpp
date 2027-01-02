#include <bitset>
#include <climits>
#include <cstring>
#include <iostream>
#include <vector>

using namespace std;

// Motivation  : Want prime numbers in range above 10^9.
const int N = 1e8 + 3;
vector<int> primes;
bitset<N> b;

// Computations : n*log(log(n))
// This is 8 times faster than boolean prime seive.
void Precomputation() {
  for (int i = 3; i * i <= N; i += 2) {
    if (b[i] == 0) {
      for (int j = i * i; j <= N; j += i) {
        b[j] = 1;
      }
    }
  }

  primes.push_back(2);
  for (int i = 3; i <= N; i += 2) {
    if (b[i] == 0) {
      primes.push_back(i);
    }
  }
}

void SegmentedSeive(int a, int b) {
  bool ss[b - a + 1]{};

  // Idea : you will iterate over your primes array and then cut off the element
  // of the segmented array.
  for (int i = 0; primes[i] * primes[i] <= b; i++) {
    // Find the first multiple of this prime[i] prime number in the range a -- >
    // b.

    int start = (a / primes[i]) * primes[i];
    if (start < a) {
      start += primes[i];
    }

    for (int j = start; j <= b; j += primes[i]) {
      int os = j;
      int shiftedscale = j - a;
      ss[shiftedscale] = 1;
    }

    // Overlap :
    if (start == primes[i]) {
      ss[start - a] = 0;
    }
  }

  for (int i = a; i <= b; i++) {
    if (ss[i - a] == 0) {
      cout << i << " ";
    }
  }
}

int main() {
  Precomputation(); // Now I have all the prime numbers in the range 1 to 10^5.
  SegmentedSeive(13, 169);

  return 0;
}

// 3 2 1 -5 -5 6 2 -7 -7 -1 -9
// Without map freq nikal sakte ho?
