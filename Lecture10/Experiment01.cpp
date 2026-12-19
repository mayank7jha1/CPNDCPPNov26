#include <climits>
#include <cstring>
#include <iostream>
#include <set>
#include <unordered_set>
using namespace std;

int main() {
  set<int> s{2, 3, 4, 5, 1, 5, 7};

  cout << s.count(5) << endl;
  cout << *s.find(5); // Iterator :
  set<int>::iterator x = s.find(5);

  if (x != s.end()) {
    cout << "Yes" << endl;
  } else {
    cout << "No" << endl;
  }

  // for (auto x : s) {
  //   cout << x << " ";
  // }

  // Same Element : All the things matches.

  int n;
  cin >> n;
  set<pair<int, int>> s1;
  multiset<int> ms;
  for (int i = 0; i < n; i++) {
    int x;
    cin >> x;
    s1.insert({x, i});
    ms.insert(x);
  }

  for (auto x : s1) {
    cout << x.first << " " << x.second << endl;
  }

  cout << endl << "-------------------------" << endl;
  for (auto x : ms) {
    cout << x << " ";
  }
  cout << ms.count(5) << endl;

  return 0;
}
