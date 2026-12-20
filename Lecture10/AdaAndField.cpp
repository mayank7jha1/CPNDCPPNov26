#include <iostream>
#include <set>
using namespace std;
#define int long long

// 1 sec : 10^9 (Program Computation)
// 1 sec : 10^8 (Algo Computation)

int32_t main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0);
  int t;
  cin >> t;
  while (t--) {
    int n, m, q;
    cin >> n >> m >> q;

    multiset<int> sx, sy;
    set<int> x, y;

    sx.insert(n);
    sy.insert(m);

    x.insert(0);
    x.insert(n);
    y.insert(0);
    y.insert(m);

    for (int i = 0; i < q; i++) {
      int a, b;
      cin >> a >> b;

      if (a == 0) {

        if (x.count(b) == 1) {
          int Lsx = *(--sx.end());
          int Lsy = *(--sy.end());
          cout << Lsx * Lsy << endl;
          continue;
        }
        set<int>::iterator large = x.upper_bound(b);
        auto alpha = large;
        set<int>::iterator small = --alpha;

        sx.erase(sx.find(*large - *small));
        sx.insert(*large - b);
        sx.insert(b - *small);
        x.insert(b);

        int Lsx = *(--sx.end());
        int Lsy = *(--sy.end());
        cout << Lsx * Lsy << endl;

      } else {

        if (y.count(b) == 1) {
          int Lsx = *(--sx.end());
          int Lsy = *(--sy.end());
          cout << Lsx * Lsy << endl;
          continue;
        }

        set<int>::iterator large = y.upper_bound(b);
        auto alpha = large;
        set<int>::iterator small = --alpha;

        sy.erase(sy.find(*large - *small));
        sy.insert(*large - b);
        sy.insert(b - *small);
        y.insert(b);

        int Lsx = *(--sx.end());
        int Lsy = *(--sy.end());
        cout << Lsx * Lsy << endl;
      }
    }
  }

  return 0;
}
