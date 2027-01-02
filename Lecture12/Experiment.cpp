#include <climits>
#include <cstring>
#include <iostream>
using namespace std;

// This : Naming Conflicts ko remove karne ke liye.
// this : Contains the address of the variable/object of the class.

class Car {
public:
  int x = 10;
  int y = 20;

  Car Count() {
    x++;
    return *this;
  }
};

int main() {
  Car c;
  // Chaining Reation:
  cout << c.Count().Count().Count().Count().Count().x << endl;

  cout << "Mayank" << " " << "Samyak" << endl;
  cout.operator<<("Mayank").operator<<(" ").operator<<("Samyak").operator<<(
      endl);



  

  return 0;
}
