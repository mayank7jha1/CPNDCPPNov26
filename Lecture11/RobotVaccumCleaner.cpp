#include <algorithm>
#include <climits>
#include <cstring>
#include <iostream>
#define int long long
#define endl "\n"

using namespace std;

int Noise(string &s) {
  int ans{};
  int counts{};

  for (int i = 0; i < s.length(); i++) {
    if (s[i] == 's') {
      counts++;
    } else {
      ans += counts;
    }
  }
  return ans;
}

bool C1(string &x, string &y) {
  string xy = x + y;
  string yx = y + x;

  if (Noise(xy) > Noise(yx)) {
    return true;
  } else {
    return false;
  }
}

int32_t main() {
  int t;
  cin >> t;

  string a[t]; // Array of String:
  for (int i = 0; i < t; i++) {
    cin >> a[i];
  }

  sort(a, a + t, C1);

  string final{""};
  for (int i = 0; i < t; i++) {
    final = final + a[i];
  }

  cout << Noise(final) << endl;


  
  return 0;
}
