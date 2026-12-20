#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
#define int long long
#define endl "\n"
const int N = 1e5 + 3;

int n, d;
int a[N]{};

int32_t main() {
  cin >> n >> d;
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }

  // I will check if i can can have answer or not?
  int bb{};
  for (int i = 0; i < n; i++) {
    if (a[i] == 0) {
      // We need to check the bb.
      if (bb < 0) {
        // You need to put the minimum possible amount to make the bb >=0.
        bb = 0;
      }
    } else {
      bb += a[i];
      if (bb > d) {
        cout << "-1" << endl;
        return 0;
      }
    }
  }

  // If I am standing here : I know there is a possible value for this
  //  question.
  // I need to minimise the trips also :

  bb = 0;
  int visit{};
  for (int i = 0; i < n; i++) {
    if (a[i] == 0) {
      if (bb < 0) {
        visit++;
        bb = d; // I will make this bb as maximum as possible.
      }
    } else {
      bb += a[i];
      if (bb > d) {
        // Now this should never happen as I know there exists one
        //  answer for this question.
        // I will again make the bb as d.
        bb = d;
      }
    }
  }

  cout << visit << endl;

  return 0;
}
