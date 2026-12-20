#include <algorithm>
#include <climits>
#include <cstring>
#include <iostream>
#include <map>
#include <vector>

using namespace std;

class Encrypter {
public:
  // Data Member :
  vector<string> d;
  map<char, string> mp;

  Encrypter(vector<char> &keys, vector<string> &values,
            vector<string> &dictionary) {
    d = dictionary;
    for (int i = 0; i < keys.size(); i++) {
      mp[keys[i]] = values[i];
    }
  }

  // Kya main dictionary ko directly Yaha par use kar sakta hu?
  //  The answer is NO.
  string encrypt(string word1) {
    string final{""};
    for (int i = 0; i < word1.size(); i++) {
      if (mp.count(word1[i]) == 0) {
        return "";
      }
      final += mp[word1[i]];
    }

    return final;
  }

  // Computations : 100*100*log(100) :10^4*log(100):
  int decrypt(string word2) {
    int count{};
    for (int i = 0; i < d.size(); i++) {
      string ans = encrypt(d[i]);
      if (ans == word2) {
        count++;
      }
    }

    return count;
  }
};

int main() {
  vector<char> keys;
  vector<string> values;
  vector<string> dictionary{"abcd", "acbd", "adbc", "badc",
                            "dacb", "cadb", "cbda", "abad"};

  int n;
  cin >> n;
  for (int i = 0; i < n; i++) {
    char ch;
    cin >> ch;
    keys.push_back(ch);
  }

  for (int i = 0; i < n; i++) {
    string ch;
    cin >> ch;
    values.push_back(ch);
  }

  Encrypter e(keys, values, dictionary); // This is a variable of
                                         // data type  encryptor  or an object
                                         // of class encryptor.

  cout << e.encrypt("abcd") << endl;
  cout << e.decrypt("eizfeiam") << endl;

  return 0;
}
