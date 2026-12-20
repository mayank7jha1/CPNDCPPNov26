#include <algorithm>
#include <climits>
#include <cstring>
#include <iostream>
#include <vector>

using namespace std;

vector<int> S1, S2; // Index of the current pair:
vector<int> f, s;

// Pair 3 : (f[3],s[3])

bool C1(int x, int y) {
  // Which pair are you currently Comparing :
  // (f[x],s[x])  and (f[y],s[y])

  if (s[x] > s[y]) {
    return true;
  } else {
    return false;
  }
}

bool C2(int x, int y) {
  // Which pair are you currently Comparing :
  // (f[x],s[x])  and (f[y],s[y])

  if (f[x] < f[y]) {
    return true;
  } else {
    return false;
  }
}

int main() {
  int n;
  cin >> n;
  for (int i = 0; i < n; i++) {
    int x, y;
    cin >> x >> y;
    f.push_back(x);
    s.push_back(y);

    if (x > y) {
      S2.push_back(i);
    } else {
      S1.push_back(i);
    }
  }

  if (S1.size() > S2.size()) {
    sort(S1.begin(), S1.begin(), C1);
    cout << S1.size() << endl;
    for (int i = 0; i < S1.size(); i++) {
      cout << (S1[i] + 1) << " ";
    }
  } else {
    sort(S2.begin(), S2.begin(), C2);
    cout << S2.size() << endl;
    for (int i = 0; i < S2.size(); i++) {
      cout << (S2[i] + 1) << " ";
    }
  }

  return 0;
}
