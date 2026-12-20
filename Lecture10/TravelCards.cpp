#include <algorithm>
#include <climits>
#include <cstring>
#include <iostream>
#include <map>
#include <vector>

using namespace std;
#define int long long

int32_t main() {
  int n, a, b, k, f;
  cin >> n >> a >> b >> k >> f;

  map<pair<string, string>, int> mp;
  string prev{""}; // Pichli trip ka endpoint:

  for (int i = 0; i < n; i++) {
    string sp, ep;
    cin >> sp >> ep;

    int cost = a;
    if (prev == sp) {
      cost = b; // This is transhipment.
    }

    prev = ep;

    if (sp > ep) {
      swap(sp, ep);
    }

    mp[{sp, ep}] += cost;
  }

  vector<int> v;
  int TotalCost = 0;
  for (auto x : mp) {
    v.push_back(x.second);
    TotalCost += x.second;
  }

  // Sort the vector v in desc. order:
  sort(v.begin(), v.end(), greater<int>());
  // sort(v.rbegin(), v.rend());
  // sort(v.begin(), v.end());
  // reverse(v.begin(), v.end());

  for (auto x : v) {
    cout << x << " ";
  }

  cout << endl;

  for (int i = 0; (i < k and i < v.size()); i++) {
    if (v[i] >= f) {
      TotalCost = TotalCost - v[i] + f;
    } else {
      break;
    }
  }

  cout << TotalCost << endl;

  return 0;
}
