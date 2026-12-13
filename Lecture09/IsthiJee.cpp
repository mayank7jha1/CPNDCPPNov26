#include <climits>
#include <cstring>
#include <iomanip>
#include <iostream>
using namespace std;

int main() {

  // cout has a precison of 6 significant digit.
  cout << 29.346768629369629 << endl;

  //<< : Insertion Operator : Overloaded :

  // setprecision : Sets the precision upto 10 significant digit.
  cout << setprecision(10) << 29.346768629369629 << endl;

  // fixed with setprecision :Sets the precision upto x in decimal point.
  cout << fixed << setprecision(10) << 29.346768629369629 << endl;

  return 0;
}
