#include <climits>
#include <csetjmp>
#include <cstring>
#include <iostream>
#include <queue>
#include <set>
using namespace std;
#define int long long
const int N = 1e3 + 3;
int t, n, d;
int st[N]{}, Lecture[N]{}, Sadness[N]{};

int32_t main() {
  cin >> t;
  while (t--) {
    cin >> n >> d;

    priority_queue<pair<int, int>> pq;
    for (int i = 0; i < n; i++) {
      cin >> st[i] >> Lecture[i] >> Sadness[i];
      pq.push({Sadness[i], i});
    }
    int LectureTaken[N]{};

    set<int> days; // This will tell me all the available days.
    for (int i = 1; i <= d; i++) {
      days.insert(i);
    }

    while (!pq.empty()) {
      pair<int, int> info = pq.top();
      pq.pop();

      int index = info.second;
      int SadnessCurrentProf = info.first;

      int StartDateOfCurrentProf = st[index];

      int IdealLastDateofCurrentProf =  
          StartDateOfCurrentProf + Lecture[index] - 1;

      for (int i = StartDateOfCurrentProf; i <= IdealLastDateofCurrentProf;
           i++) {
        set<int>::iterator f = days.lower_bound(i);
        if (f == days.end()) {
          break;
        } else {
          LectureTaken[index]++;
          days.erase(f);
        }
      }
    }

    int TotalSadness = 0;

    for (int i = 0; i < n; i++) {
      TotalSadness += ((Lecture[i] - LectureTaken[i]) * Sadness[i]);
    }

    cout << TotalSadness << endl;
  }
  return 0;
}
