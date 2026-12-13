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

  int MRFOH = sb * pb + ss * ps + sc * pc;

  // Idea : I try to make as many hamburger as I can from the kitchen items.

  int ans = 0;
  while (true) {
    if (((sb == 0) or (nb == 0)) and ((ss == 0) or (ns == 0)) and ((sc == 0) or
        (nc == 0))) {
      break;
    }

    // Money required to buy the current hamburger:
    int EM = 0;
    if (nb < sb) {
      EM += ((sb - nb) * pb);
    }

    if (ns < ss) {
      EM += ((ss - ns) * ps);
    }

    if (nc < sc) {
      EM += ((sc - nc) * pc);
    }

    if (EM > rs) {
      // Main Current Hamburger nahi bana sakta :
      break;
    }

    rs -= EM;
    ans++;

    // Update the kitchen items also at the end.
    if (nb >= sb) {
      nb -= sb;
    } else {
      nb = 0;
    }

    if (ns >= ss) {
      ns -= ss;
    } else {
      ns = 0;
    }

    if (nc >= sc) {
      nc -= sc;
    } else {
      nc = 0;
    }
  }

  ans = ans + (rs / MRFOH);
  cout << ans << endl;

  return 0;
}
