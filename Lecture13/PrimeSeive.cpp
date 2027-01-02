#include <bitset>
#include <climits>
#include <cstring>
#include <iostream>
#include <vector>

using namespace std;
const int N = 1e8 + 3;

// Space : 10^5 * 1 bytes : 10^5*8 bits.
bool p[N]{}; // p[i] = 0 that means ye number prime hain varna p[i] = 1 that
             // means ye number non prime hain.
vector<int> primes, primes02;

bitset<N> b; // By default all the bits are zero.
// THis is 8 times faster also saves memory upt 8 times.

// Computations : n*log(log(n))
void Precomputation() {

  /*
   *  Since I want all the prime numbers :
   *  Multiple of 2 can never be prime.
   *
   *
   *
   *
   */

  for (int i = 3; i * i <= N; i += 2) {
    if (p[i] == 0) {
      // I want to cut all its multiple till N.
      for (int j = i * i; j <= N; j += i) {
        p[j] = 1; // Now all these numbers are non prime.
      }
    }
  }

  primes.push_back(2);
  for (int i = 3; i <= N; i += 2) {
    if (p[i] == 0) {
      primes.push_back(i);
    }
  }
}

// This is 8 times faster than boolean prime seive.
void Precomputation02() {
  for (int i = 3; i * i <= N; i += 2) {
    if (b[i] == 0) {
      // I want to cut all its multiple till N.
      for (int j = i * i; j <= N; j += i) {
        b[j] = 1; // Now all these numbers are non prime.
      }
    }
  }

  primes02.push_back(2);
  for (int i = 3; i <= N; i += 2) {
    if (b[i] == 0) {
      primes02.push_back(i);
    }
  }
}

int main() {
  Precomputation02();

  for (int x : primes02) {
    cout << x << " ";
  }
  cout << endl << "-----------------" << endl;
  //
  //   for (int i = 0; i < b.size(); i++) {
  //     cout << b[i] << " ";
  //   }

  return 0;
}
