#include <climits>
#include <cstdint>
#include <cstring>
#include <iostream>
using namespace std;
#define int long long

int32_t main() {
  string r;
  cin >> r;
  int nb, ns, nc;
  cin >> nb >> ns >> nc;

  int pb, ps, pc;
  cin >> pb >> ps >> pc;

  int rs;
  cin >> rs;

  int sb{}, ss{}, sc{};

  for (int i = 0; i < r.length(); i++) {
    if (r[i] == 'B') {
      sb++;
    } else if (r[i] == 'S') {
      ss++;
    } else {
      sc++;
    }
  }

  int ans = 0;
  int s = 0, e = 1e12 + 100;
  while (s <= e) {
    int mid = (s + e) / 2;

    // Kya main mid amount of hamburger bana sakta hu?
    int EBM = (mid * sb - nb) * pb;
    if (EBM < 0) {
      EBM = 0;
    }

    int ESM = (mid * ss - ns) * ps;
    if (ESM < 0) {
      ESM = 0;
    }

    int ECM = (mid * sc - nc) * pc;
    if (ECM < 0) {
      ECM = 0;
    }

    int EM = EBM + ESM + ECM;

    if (EM <= rs) {
      ans = mid;
      s = mid + 1;
    } else {
      e = mid - 1;
    }
  }

  cout << ans << endl;

  return 0;
}
