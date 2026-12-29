#include <climits>
#include <cstring>
#include <iostream>
using namespace std;

class CoOrdinates {
private:
  int x, y, z;

public:
  CoOrdinates() {
    x = 10;
    y = 20;
    z = 30;
  }

  friend CoOrdinates operator+(int x1, CoOrdinates &d);

  CoOrdinates(int x, int y, int z) {
    this->x = x;
    this->y = y;
    this->z = z;
  }

  // Member Function:
  CoOrdinates operator+(CoOrdinates &d) {
    x += d.x;
    y += d.y;
    z += d.z;
    return *this;
  }
};

// Non Member Function :
CoOrdinates operator+(int x1, CoOrdinates &d) {
  CoOrdinates m;
  m.x = x1 + d.x;
  m.y = d.y;
  m.z = d.z;

  return m;
}

int main() {

  CoOrdinates c;
  CoOrdinates d(30, 20, 90);

  // Operator Overloading using non member funtion:
  CoOrdinates z = 90 + c; // 90.operator+(c):
  // operator+(90,c);

  // Operator Overlaoding using member function:
  CoOrdinates a = c + d;
  cout << a.x << " " << a.y << " " << a.z << endl;

  return 0;
}
