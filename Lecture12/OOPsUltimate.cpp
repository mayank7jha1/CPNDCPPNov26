#include <algorithm>
#include <cstring>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

/*
 * OOPs in C++ : Everything in one file.
 *
 * How to use this file in class :
 * Har topic apne namespace mein hai (T01, T02, ...) taki hum "Car" jaisa
 * naam baar baar use kar sake. Har namespace ka apna Demo() hai.
 * main() saare Demo() ko order mein call karta hai, jo topic abhi nahi
 * padhana usko main() mein comment kar do.
 *
 * Topics :
 *  Part A : Classes and Objects
 *   T01. Class and Object, struct vs class
 *   T02. Access Modifiers (public, private, protected)
 *   T03. Constructors (default, parameterised, overloading, default arguments,
 *        initialiser list, const members, delegating, explicit)
 *   T04. Passing Objects (value, reference, const reference), const functions
 *   T05. Copy Constructor (shallow copy vs deep copy)
 *   T06. Copy Assignment Operator (self assignment, chaining)
 *   T07. Destructor, Rule of Three, Move Constructor (Rule of Five)
 *   T08. this pointer
 *   T09. static members
 *   T10. Dynamic Objects, Array and Vector of Objects, sorting objects
 *   T11. friend function and friend class
 *   T12. Operator Overloading
 *   T13. Templates (function template and class template)
 *
 *  Part B : The Four Pillars
 *   T14. Encapsulation
 *   T15. Inheritance : basics, protected, constructor/destructor order
 *   T16. Modes of Inheritance (public, protected, private)
 *   T17. Types of Inheritance + Diamond Problem + virtual inheritance
 *   T18. Polymorphism 1 : Compile Time (overloading)
 *   T19. Function Overriding + Name Hiding
 *   T20. Polymorphism 2 : Run Time (virtual functions, override, final, vtable)
 *   T21. Virtual Destructor
 *   T22. Abstraction (pure virtual functions, abstract class, interface)
 *
 *  Part C : Good to know
 *   T23. Object Slicing, Upcasting and Downcasting (dynamic_cast)
 *   T24. Composition vs Inheritance (has-a vs is-a)
 *   T25. Smart Pointers (unique_ptr, shared_ptr)
 *
 *  End of file : Interview Questions with one line answers.
 */

void Line() { cout << endl << "------------------------------" << endl; }

void Heading(string s) {
  cout << endl << "==============================" << endl;
  cout << s << endl;
  cout << "==============================" << endl;
}

/* ===================================================================== */
/*                     PART A : CLASSES AND OBJECTS                      */
/* ===================================================================== */

// T01 : Class and Object
// Class : Blueprint of your own data type (user defined data type).
// Object : A variable of that class. Har object ki apni copy hoti hai
//          data members ki, member functions sab objects share karte hain.
// Class ke andar do cheezein hoti hain :
//  1. Data Members      (properties : name, color, price)
//  2. Member Functions  (behaviour : Start(), Print())
namespace T01 {

class Car {
public:
  string name{"BMW"};
  string color{"Black"};
  int speed{0};

  void Accelerate(int x) { speed = speed + x; }

  void Print() {
    cout << name << " " << color << " running at " << speed << endl;
  }
};

// struct vs class : Dono same hain, bas ek difference :
// struct mein sab by default public hota hai, class mein by default private.
struct Point {
  int x;
  int y;
};

class PointC {
  int x; // private by default
};

void Demo() {
  Heading("T01 : Class and Object");

  Car c;            // c is an object of class Car.
  c.Accelerate(40); // . (dot) operator se member access karte hain.
  c.Print();

  Car d;
  d.name = "Audi";
  d.Accelerate(80);
  d.Print();
  c.Print(); // c pe d ka koi asar nahi, dono ki apni copy hai.

  Point p;
  p.x = 3; // allowed : struct is public by default
  p.y = 4;
  cout << "Point : " << p.x << " " << p.y << endl;

  // PointC q;
  // q.x = 3; // Error : x is private in class PointC

  // Size of an object = size of its data members (+ padding).
  // Member functions object ke size mein count nahi hote.
  cout << "sizeof(Point) = " << sizeof(Point) << endl;
  Line();
}

} // namespace T01

// T02 : Access Modifiers
// public    : Class ke bahar se bhi access ho sakta hai.
// private   : Sirf class ke andar (member functions aur friends) se.
// protected : Class ke andar + derived (child) classes ke andar. (T15 mein)
namespace T02 {

class Car {
public:
  string name{"BMW"};

private:
  int price{100000};

protected:
  int engineNo{777};

public:
  // private member ko bahar dikhane ka controlled tareeka : Getter
  int GetPrice() { return price; }
};

void Demo() {
  Heading("T02 : Access Modifiers");
  Car c;
  cout << c.name << endl;
  cout << c.GetPrice() << endl;
  // cout << c.price << endl;    // Error : price is private
  // cout << c.engineNo << endl; // Error : engineNo is protected
  Line();
}

} // namespace T02

// T03 : Constructors
// Constructor : Special member function jo object bante hi apne aap call hota
// hai.
//  1. Naam class ke naam jaisa hota hai.
//  2. Koi return type nahi hota (void bhi nahi).
//  3. Sirf object ki definition ke time call hota hai.
// Agar aapne koi bhi constructor nahi banaya toh compiler default constructor
// deta hai. Agar aapne parameterised constructor banaya, toh default
// constructor aapko khud banana padega.
namespace T03 {

class Car {
public:
  string name;
  string color;
  int price;

  // 1. Default Constructor :
  Car() {
    cout << "Inside Default Constructor" << endl;
    name = "Unknown";
    color = "White";
    price = 0;
  }

  // 2. Parameterised Constructor :
  Car(string n, string c, int p) {
    cout << "Inside Parameterised Constructor" << endl;
    name = n;
    color = c;
    price = p;
  }

  // 3. Constructor Overloading : same naam, alag parameters.
  // 4. Default Arguments : color nahi diya toh "Black" le lo.
  Car(string n, int p, string c = "Black") {
    cout << "Inside Parameterised Constructor 02" << endl;
    name = n;
    price = p;
    color = c;
  }

  void Print() { cout << name << " " << color << " " << price << endl; }
};

// 5. Initialiser List : Members ko body chalne se pehle hi initialise karta
// hai. const members aur reference members ko sirf yahin initialise kar
// sakte hain, kyunki unko baad mein assign nahi kar sakte.
class Student {
public:
  const int roll; // const : ek baar set, phir change nahi hoga.
  string &school; // reference : kisi aur variable ka doosra naam.
  int marks;

  Student(int r, string &s, int m) : roll(r), school(s), marks(m) {
    // roll = r; // Error : const ko assign nahi kar sakte.
  }

  // 6. Delegating Constructor : Ek constructor doosre ko call kare.
  Student(int r, string &s) : Student(r, s, 0) {
    cout << "Delegated to the 3 parameter constructor" << endl;
  }

  void Print() { cout << roll << " " << school << " " << marks << endl; }
};

// 7. explicit : Single parameter constructor se hidden conversion rok deta hai.
class Meter {
public:
  int m;

  explicit Meter(int x) { m = x; }
};

void Show(Meter a) { cout << "Meter : " << a.m << endl; }

void Demo() {
  Heading("T03 : Constructors");
  Car a;
  a.Print();
  Car b("Audi", "Grey", 5000000);
  b.Print();
  Car c("Alto", 300000);
  c.Print();
  Car d{"Nexon", "Blue", 900000}; // {} se bhi constructor call hota hai.
  d.Print();

  string school = "DPS";
  Student s(42, school, 95);
  s.Print();
  Student t(43, school);
  t.Print();

  Show(Meter(5));
  // Show(5); // Error because of explicit, warna 5 chupke se Meter ban jata.
  Line();
}

} // namespace T03

// T04 : Passing Objects to Functions
// By value     : Poori copy banti hai (copy constructor chalta hai). Slow for
//                big objects, aur changes original pe nahi hote.
// By reference : Copy nahi banti, changes original pe hote hain.
// By const ref : Copy bhi nahi, change bhi nahi kar sakte. Best for reading.
// const member function : Object ko change nahi kar sakta. Const objects
// sirf const functions call kar sakte hain.
namespace T04 {

class Customer {
public:
  string name;
  int credits;
  mutable int views = 0; // mutable : const function mein bhi change ho sakta.

  Customer(string n, int c) {
    name = n;
    credits = c;
  }

  void Print() const {
    // credits = 0; // Error : const function cannot change data members
    views++; // allowed because views is mutable
    cout << name << " " << credits << endl;
  }
};

void AddByValue(Customer c) { c.credits = c.credits + 100; }

void AddByReference(Customer &c) { c.credits = c.credits + 100; }

void PrintByConstRef(const Customer &c) {
  // c.credits = 0; // Error : c is const
  c.Print();
}

void Demo() {
  Heading("T04 : Passing Objects, const functions");
  Customer c("Ramanujan", 1729);
  AddByValue(c);
  c.Print(); // still 1729
  AddByReference(c);
  c.Print(); // now 1829
  PrintByConstRef(c);

  const Customer d("Aryabhata", 0);
  d.Print(); // const object can call only const functions
  cout << "Views of d : " << d.views << endl;
  Line();
}

} // namespace T04

// T05 : Copy Constructor
// C++ har class ko 4 cheezein apne aap deta hai :
//  1. Default Constructor  2. Copy Constructor
//  3. Copy Assignment      4. Destructor
// Copy Constructor : Naya object kisi purane object se banana : Car f(d);
// Default copy constructor SHALLOW copy karta hai : pointer ki value
// (address) copy hoti hai, array nahi. Dono objects ek hi heap memory ko
// point karte hain.
// Deep copy : Naya memory banao aur usme values copy karo.
// Parameter reference hi kyun? Agar by value lete toh parameter banane ke
// liye phir copy constructor chalta -> infinite recursion.
namespace T05 {

class ShallowCar {
public:
  char *engine;

  ShallowCar(const char *e) {
    engine = new char[strlen(e) + 1];
    strcpy(engine, e);
  }
  // No copy constructor : compiler wala shallow copy karega.
  // Destructor bhi nahi likha, warna dono objects same memory delete
  // karenge (double delete -> crash).
};

class DeepCar {
public:
  char *engine;

  DeepCar(const char *e) {
    engine = new char[strlen(e) + 1];
    strcpy(engine, e);
  }

  // My own Copy Constructor : Deep Copy
  DeepCar(const DeepCar &d) {
    cout << "Inside My Copy Constructor" << endl;
    engine = new char[strlen(d.engine) + 1];
    strcpy(engine, d.engine);
  }

  ~DeepCar() { delete[] engine; }
};

void Demo() {
  Heading("T05 : Copy Constructor, Shallow vs Deep");
  ShallowCar a("V8");
  ShallowCar b(a); // shallow copy
  b.engine[0] = 'W';
  cout << "Shallow : a = " << a.engine << ", b = " << b.engine << endl;
  // Dono badal gaye kyunki dono same array ko point kar rahe hain.
  delete[] a.engine; // ek hi baar free karna hai, dono same hain

  DeepCar c("V8");
  DeepCar d(c);  // deep copy
  DeepCar e = c; // ye bhi copy constructor hai, assignment nahi
  d.engine[0] = 'W';
  cout << "Deep : c = " << c.engine << ", d = " << d.engine
       << ", e = " << e.engine << endl;
  Line();
}

} // namespace T05

// T06 : Copy Assignment Operator
// Dono objects pehle se bane hue hain, ab ek ko doosre jaisa banana : z = g;
// Steps :
//  1. Self assignment check (a = a) warna apni hi memory delete kar denge.
//  2. Purani memory free karo.
//  3. Nayi memory lo aur deep copy karo.
//  4. return *this by reference, taki a = b = c chal sake.
namespace T06 {

class Car {
public:
  char *engine;
  int price;

  Car(const char *e, int p) {
    engine = new char[strlen(e) + 1];
    strcpy(engine, e);
    price = p;
  }

  Car(const Car &d) {
    engine = new char[strlen(d.engine) + 1];
    strcpy(engine, d.engine);
    price = d.price;
  }

  Car &operator=(const Car &d) {
    cout << "Inside My Copy Assignment Operator" << endl;
    if (this == &d) {
      return *this;
    }
    delete[] engine;
    engine = new char[strlen(d.engine) + 1];
    strcpy(engine, d.engine);
    price = d.price;
    return *this;
  }

  ~Car() { delete[] engine; }

  void Print() { cout << engine << " " << price << endl; }
};

void Demo() {
  Heading("T06 : Copy Assignment Operator");
  Car g("Z9", 500);
  Car z("V8", 100);
  Car y("V6", 50);
  z = g; // z.operator=(g)
  z.Print();
  y = z = g; // chaining works because we return Car&
  y.Print();
  Line();
}

} // namespace T06

// T07 : Destructor
// Destructor : Object khatam hote hi apne aap call hota hai. Naam ~ClassName.
// No parameters, no return type, sirf ek hi ho sakta hai (overload nahi).
// Kaam : Constructor ne jo heap memory li thi usko free karna.
// Order : Jo object pehle bana, wo sabse baad mein destroy hota hai (LIFO).
//
// Rule of Three : Agar class ko destructor, copy constructor ya copy
// assignment mein se kisi ek ki bhi zaroorat hai (heap memory), toh teeno
// likho.
// Rule of Five (C++11) : + Move Constructor + Move Assignment.
// Move : Temporary object ki memory "chura" lo, copy mat karo. Fast.
namespace T07 {

class Box {
public:
  string name;
  int *a;
  int n;

  Box(string s, int k) {
    name = s;
    n = k;
    a = new int[n];
    for (int i = 0; i < n; i++) {
      a[i] = i;
    }
    cout << "Constructor of " << name << endl;
  }

  Box(const Box &b) {
    name = b.name + "_copy";
    n = b.n;
    a = new int[n];
    for (int i = 0; i < n; i++) {
      a[i] = b.a[i];
    }
    cout << "Copy Constructor : " << name << endl;
  }

  // Move Constructor : && means "temporary object" (rvalue reference).
  Box(Box &&b) {
    name = b.name + "_moved";
    n = b.n;
    a = b.a;       // memory le li
    b.a = nullptr; // purane ko khaali kar diya, warna double delete
    b.n = 0;
    cout << "Move Constructor : " << name << endl;
  }

  Box &operator=(const Box &b) {
    if (this == &b) {
      return *this;
    }
    delete[] a;
    n = b.n;
    a = new int[n];
    for (int i = 0; i < n; i++) {
      a[i] = b.a[i];
    }
    return *this;
  }

  ~Box() {
    cout << "Destructor of " << name << endl;
    delete[] a; // delete on nullptr is safe
  }
};

void Demo() {
  Heading("T07 : Destructor, Rule of Three / Five");
  Box b1("b1", 5);
  Box b2("b2", 3);
  {
    Box b3("b3", 2);
    cout << "b3 ka scope khatam" << endl;
  } // b3 destroyed here

  Box b4(b1);            // copy
  Box b5(std::move(b2)); // move : b2 is now empty
  cout << "End of Demo, now destructors run in reverse order :" << endl;
}

} // namespace T07

// T08 : this pointer
// this : Har member function ke andar ek hidden pointer jo current object ka
// address hold karta hai (jis object ne function call kiya).
// Uses :
//  1. Naming conflict resolve karna : this->color = color;
//  2. Current object return karna (chaining) : return *this;
// Note : Return type Mayank& (reference) ho toh same object return hota hai.
// Return type Mayank (value) ho toh har baar copy return hoti hai, toh chain
// copies pe chalti hai, original pe sirf pehli call ka asar hota hai.
namespace T08 {

class Mayank {
public:
  int x = 0;
  int y = 0;
  int count = 0;

  void Update(int x, int y) {
    this->x = x; // left : data member, right : parameter
    (*this).y = y;
  }

  Mayank &IncRef() {
    count++;
    return *this;
  }

  Mayank IncValue() {
    count++;
    return *this;
  }

  void WhoAmI() { cout << "My address : " << this << endl; }
};

void Demo() {
  Heading("T08 : this pointer");
  Mayank m;
  m.Update(10, 20);
  cout << m.x << " " << m.y << endl;

  m.IncRef().IncRef().IncRef();
  cout << "After 3 IncRef calls, count = " << m.count << endl; // 3

  Mayank n;
  n.IncValue().IncValue().IncValue();
  cout << "After 3 IncValue calls, count = " << n.count << endl; // 1

  m.WhoAmI();
  cout << "Address of m : " << &m << endl;
  Line();
}

} // namespace T08

// T09 : static members
// static data member : Poori class ki ek hi copy, saare objects share karte
// hain. Class ke bahar define karna padta hai (C++14 mein).
// static member function : Object ke bina call : ClassName::Function().
// Iske andar this nahi hota, isliye sirf static members access kar sakta hai.
namespace T09 {

class Student {
public:
  string name;
  static int total; // declaration

  Student(string s) {
    name = s;
    total++;
  }

  ~Student() { total--; }

  static int GetTotal() {
    // cout << name; // Error : no object here, so no name
    return total;
  }
};

int Student::total = 0; // definition

void Demo() {
  Heading("T09 : static members");
  cout << "Students : " << Student::GetTotal() << endl;
  Student a("Riya");
  Student b("Aman");
  cout << "Students : " << Student::GetTotal() << endl;
  {
    Student c("Kabir");
    cout << "Students : " << c.total << endl; // object se bhi access ho sakta
  }
  cout << "Students : " << Student::total << endl;
  Line();
}

} // namespace T09

// T10 : Dynamic Objects, Array of Objects, Vector of Objects
// new Car(...) : Object heap pe banta hai, hume pointer milta hai.
// Pointer se member access : (*p).name ya p->name
// Heap object khud destroy nahi hota, delete karna padta hai.
namespace T10 {

class Customer {
public:
  string name;
  int age;

  Customer() {
    name = "None";
    age = 0;
  }

  Customer(string n, int a) {
    name = n;
    age = a;
  }

  ~Customer() {
    if (name == "Ramanujan") {
      cout << "Destructor of " << name << endl;
    }
  }
};

// Comparator : true return karo agar a ko b se pehle aana chahiye.
bool AgeCmp(const Customer &a, const Customer &b) { return a.age < b.age; }

void Demo() {
  Heading("T10 : Dynamic Objects, Array and Vector of Objects");
  Customer *p = new Customer("Ramanujan", 32);
  cout << (*p).name << " " << p->age << endl;
  delete p; // destructor runs here (warna memory leak)

  Customer *arr = new Customer[2]; // default constructor runs 2 times
  arr[0].name = "A";
  arr[1].name = "B";
  delete[] arr; // [] zaroori : har object ka destructor chalega

  vector<Customer> v;
  v.push_back(Customer("JC Bose", 78)); // temporary banake copy
  v.emplace_back("Aryabhata", 74);      // seedha vector ke andar banata hai
  v.emplace_back("Homi", 56);
  sort(v.begin(), v.end(), AgeCmp);
  for (int i = 0; i < (int)v.size(); i++) {
    cout << v[i].name << " " << v[i].age << endl;
  }
  // Lambda comparator : same kaam, inline
  sort(v.begin(), v.end(),
       [](const Customer &a, const Customer &b) { return a.name < b.name; });
  for (auto &c : v) {
    cout << c.name << " ";
  }
  cout << endl;
  Line();
}

} // namespace T10

// T11 : friend
// friend function : Class ka member nahi hai, phir bhi private members access
// kar sakta hai. Class khud batati hai ki mera dost kaun hai.
// friend class : Uske saare functions mere private access kar sakte hain.
// Friendship : one way hai, inherit nahi hoti, transitive nahi hai.
namespace T11 {

class Car {
private:
  int price = 500000;

public:
  friend void ShowPrice(const Car &c);
  friend class Mechanic;
};

void ShowPrice(const Car &c) {
  cout << "Price (via friend function) : " << c.price << endl;
}

class Mechanic {
public:
  void Discount(Car &c, int d) {
    c.price = c.price - d; // allowed : Mechanic is a friend class
    cout << "Price after discount : " << c.price << endl;
  }
};

void Demo() {
  Heading("T11 : friend function and friend class");
  Car c;
  ShowPrice(c);
  Mechanic m;
  m.Discount(c, 25000);
  Line();
}

} // namespace T11

// T12 : Operator Overloading
// Operators ko apni class ke liye naya matlab dena : a + b, a == b, cout << a
// a + b ka matlab hai a.operator+(b) (member) ya operator+(a, b) (non member).
// Jab left side pe aapka object nahi hai (90 + a, cout << a) tab non member
// (aksar friend) banana padta hai.
// Overload nahi ho sakte : ::  .  .*  ?:  sizeof
namespace T12 {

class CoOrdinates {
private:
  int x;
  int y;
  int z;

public:
  CoOrdinates() {
    x = 0;
    y = 0;
    z = 0;
  }

  CoOrdinates(int x, int y, int z) {
    this->x = x;
    this->y = y;
    this->z = z;
  }

  // Binary + as member : m + n
  CoOrdinates operator+(const CoOrdinates &n) const {
    return CoOrdinates(x + n.x, y + n.y, z + n.z);
  }

  // 90 + n : left side int hai, toh non member friend
  friend CoOrdinates operator+(int k, const CoOrdinates &n);

  // Comparison
  bool operator==(const CoOrdinates &n) const {
    return x == n.x and y == n.y and z == n.z;
  }

  bool operator<(const CoOrdinates &n) const {
    if (x != n.x) {
      return x < n.x;
    }
    if (y != n.y) {
      return y < n.y;
    }
    return z < n.z;
  }

  // Subscript : p[0], p[1], p[2]
  int &operator[](int i) {
    if (i == 0) {
      return x;
    }
    if (i == 1) {
      return y;
    }
    return z;
  }

  // Prefix ++p : pehle badhao, phir naya return
  CoOrdinates &operator++() {
    x++;
    y++;
    z++;
    return *this;
  }

  // Postfix p++ : dummy int parameter, purana return
  CoOrdinates operator++(int) {
    CoOrdinates old = *this;
    x++;
    y++;
    z++;
    return old;
  }

  // Stream operators : cout << p, cin >> p
  friend ostream &operator<<(ostream &os, const CoOrdinates &p);
  friend istream &operator>>(istream &is, CoOrdinates &p);
};

CoOrdinates operator+(int k, const CoOrdinates &n) {
  return CoOrdinates(k + n.x, n.y, n.z);
}

ostream &operator<<(ostream &os, const CoOrdinates &p) {
  os << "(" << p.x << ", " << p.y << ", " << p.z << ")";
  return os; // return os taki cout << a << b chain ho sake
}

istream &operator>>(istream &is, CoOrdinates &p) {
  is >> p.x >> p.y >> p.z;
  return is;
}

// Functor : () overload. Object function ki tarah call hota hai.
// sort aur priority_queue mein comparator ki tarah use hota hai.
class Greater {
public:
  bool operator()(int a, int b) const { return a > b; }
};

void Demo() {
  Heading("T12 : Operator Overloading");
  CoOrdinates m(10, 7, 1);
  CoOrdinates n(2, 4, 9);
  CoOrdinates o = m + n;  // m.operator+(n)
  CoOrdinates a = 90 + n; // operator+(90, n)
  cout << "m + n = " << o << endl;
  cout << "90 + n = " << a << endl;
  cout << "m == n : " << (m == n) << ", n < m : " << (n < m) << endl;
  m[0] = 100;
  cout << "After m[0] = 100 : " << m << endl;
  cout << "m++ returns " << m++ << ", now m = " << m << endl;
  cout << "++m returns " << ++m << endl;

  vector<int> v = {5, 1, 4, 2};
  sort(v.begin(), v.end(), Greater());
  for (int x : v) {
    cout << x << " ";
  }
  cout << endl;
  Line();
}

} // namespace T12

// T13 : Templates
// Ek hi code, alag alag data types ke liye. Compiler har type ke liye alag
// version bana deta hai (compile time). Ye bhi compile time polymorphism hai.
namespace T13 {

template <typename T> T Max(T a, T b) {
  if (a > b) {
    return a;
  }
  return b;
}

// Apna pair :
template <typename T, typename U> class Pair {
public:
  T first;
  U second;

  Pair(T a, U b) {
    first = a;
    second = b;
  }
};

// Apna chhota sa vector : doubling capacity
template <typename T> class Vector {
private:
  T *a;
  int n;
  int cap;

public:
  Vector() {
    n = 0;
    cap = 1;
    a = new T[cap];
  }

  Vector(const Vector &) = delete;            // copy band (Rule of Three ka
  Vector &operator=(const Vector &) = delete; // shortcut : = delete)

  ~Vector() { delete[] a; }

  void push_back(T x) {
    if (n == cap) {
      cap = 2 * cap;
      T *b = new T[cap];
      for (int i = 0; i < n; i++) {
        b[i] = a[i];
      }
      delete[] a;
      a = b;
    }
    a[n] = x;
    n++;
  }

  int size() const { return n; }

  int capacity() const { return cap; }

  T &operator[](int i) { return a[i]; }
};

void Demo() {
  Heading("T13 : Templates");
  cout << Max(3, 7) << " " << Max(2.5, 1.5) << " " << Max<string>("abc", "abd")
       << endl;
  Pair<string, int> p("Marks", 95);
  cout << p.first << " " << p.second << endl;
  Vector<int> v;
  for (int i = 1; i <= 5; i++) {
    v.push_back(i * i);
    cout << "size " << v.size() << " capacity " << v.capacity() << endl;
  }
  for (int i = 0; i < v.size(); i++) {
    cout << v[i] << " ";
  }
  cout << endl;
  Line();
}

} // namespace T13

/* ===================================================================== */
/*                     PART B : THE FOUR PILLARS                         */
/*   Encapsulation, Inheritance, Polymorphism, Abstraction               */
/* ===================================================================== */

// T14 : Encapsulation
// Data (members) aur us data pe kaam karne wale functions ko ek unit (class)
// mein band karna, aur data ko private rakhna (Data Hiding).
// Bahar wala data ko sirf public functions se chhu sakta hai, aur wo
// functions rules check karte hain. Isse object kabhi galat state mein nahi
// jata (balance kabhi negative nahi hoga).
// Example : Car ka price private, SetPrice discount max 25000 hi deta hai.
namespace T14 {

class BankAccount {
private:
  string owner;
  long long balance;
  vector<string> history;

public:
  BankAccount(string o, long long b) {
    owner = o;
    balance = 0;
    Deposit(b);
  }

  bool Deposit(long long x) {
    if (x <= 0) {
      cout << "Deposit rejected : amount must be positive" << endl;
      return false;
    }
    balance = balance + x;
    history.push_back("+" + to_string(x));
    return true;
  }

  bool Withdraw(long long x) {
    if (x <= 0 or x > balance) {
      cout << "Withdraw rejected : invalid amount or low balance" << endl;
      return false;
    }
    balance = balance - x;
    history.push_back("-" + to_string(x));
    return true;
  }

  // Getter only, no setter : balance sirf Deposit/Withdraw se badlega.
  long long GetBalance() const { return balance; }

  void PrintHistory() const {
    cout << owner << " : ";
    for (auto &s : history) {
      cout << s << " ";
    }
    cout << "= " << balance << endl;
  }
};

void Demo() {
  Heading("T14 : Encapsulation");
  BankAccount acc("Mayank", 1000);
  acc.Withdraw(300);
  acc.Withdraw(5000); // rejected
  acc.Deposit(-50);   // rejected
  // acc.balance = 1000000; // Error : balance is private
  acc.PrintHistory();
  Line();
}

} // namespace T14

// T15 : Inheritance
// Ek class (Child / Derived) doosri class (Parent / Base) ki properties aur
// functions le leti hai. Relationship : "is-a" (Car is a Vehicle).
// Fayda : Code reuse, aur polymorphism ka base.
// Syntax : class Car : public Vehicle { ... };
// Kya inherit nahi hota : constructors, destructor, copy assignment, friends.
// private members child mein hote toh hain, par child unhe directly access
// nahi kar sakta. protected members child access kar sakta hai.
// Order : Constructor : Parent pehle, phir Child.
//         Destructor  : Child pehle, phir Parent (ulta).
namespace T15 {

class Vehicle {
private:
  int chassisNo;

protected:
  int wheels;

public:
  string brand;

  Vehicle() {
    cout << "Vehicle default constructor" << endl;
    chassisNo = 0;
    wheels = 0;
    brand = "None";
  }

  Vehicle(string b, int w) {
    cout << "Vehicle parameterised constructor" << endl;
    brand = b;
    wheels = w;
    chassisNo = 1234;
  }

  ~Vehicle() { cout << "Vehicle destructor" << endl; }

  int GetChassis() { return chassisNo; }

  void Honk() { cout << brand << " says Beep" << endl; }
};

class Car : public Vehicle {
public:
  int seats;

  // Parent ka parameterised constructor initialiser list se call karo,
  // warna parent ka default constructor chalega.
  Car(string b, int s) : Vehicle(b, 4) {
    cout << "Car constructor" << endl;
    seats = s;
  }

  ~Car() { cout << "Car destructor" << endl; }

  void Print() {
    // cout << chassisNo; // Error : private in Vehicle
    cout << brand << " has " << wheels << " wheels and " << seats
         << " seats, chassis " << GetChassis() << endl;
  }
};

void Demo() {
  Heading("T15 : Inheritance basics");
  {
    Car c("Honda", 5);
    c.Honk(); // inherited from Vehicle
    c.Print();
    // cout << c.wheels; // Error : protected, bahar se nahi
    cout << "sizeof(Vehicle) = " << sizeof(Vehicle)
         << ", sizeof(Car) = " << sizeof(Car) << endl;
  }
  Line();
}

} // namespace T15

// T16 : Modes of Inheritance
// class B : public A    -> A ka public, B mein public. protected -> protected
// class B : protected A -> A ka public aur protected, B mein protected
// class B : private A   -> A ka public aur protected, B mein private
// (A ka private kabhi bhi B mein accessible nahi hota.)
// Default : class ke liye private, struct ke liye public.
//
//   Base member   | public inh. | protected inh. | private inh.
//   public        | public      | protected      | private
//   protected     | protected   | protected      | private
//   private       | no access   | no access      | no access
namespace T16 {

class A {
public:
  int x = 1;

protected:
  int y = 2;

private:
  int z = 3;
};

class PublicB : public A {
public:
  void Show() {
    cout << "PublicB sees x = " << x << ", y = " << y << endl;
    // cout << z; // Error : private in A
  }
};

class ProtectedB : protected A {
public:
  void Show() { cout << "ProtectedB sees x = " << x << ", y = " << y << endl; }
};

class PrivateB : private A {
public:
  void Show() { cout << "PrivateB sees x = " << x << ", y = " << y << endl; }
};

class GrandChild : public ProtectedB {
public:
  void Show2() {
    cout << "GrandChild of ProtectedB still sees x = " << x
         << endl; // protected
  }
};

void Demo() {
  Heading("T16 : Modes of Inheritance");
  PublicB a;
  a.Show();
  cout << "a.x from outside = " << a.x << endl; // public stays public

  ProtectedB b;
  b.Show();
  // cout << b.x; // Error : x became protected in ProtectedB

  PrivateB c;
  c.Show();
  // cout << c.x; // Error : x became private in PrivateB

  GrandChild g;
  g.Show2();
  Line();
}

} // namespace T16

// T17 : Types of Inheritance
//  1. Single       : A -> B
//  2. Multilevel   : A -> B -> C
//  3. Hierarchical : A -> B, A -> C (ek parent, kai children)
//  4. Multiple     : A, B -> C (kai parents) (Java mein classes ke liye nahi)
//  5. Hybrid       : upar walon ka mix, jaise Diamond
//
// Diamond Problem :
/*
 *        Person
 *        /    \
 *   Student  Employee
 *        \    /
 *         Intern
 */
// Intern mein Person ki 2 copies aa jati hain, toh intern.name ambiguous.
// Solution : virtual inheritance : class Student : virtual public Person
// Ab Person ki sirf ek copy banti hai, aur Person ka constructor sabse
// neeche wali class (Intern) khud call karti hai.
namespace T17 {

// Multilevel :
class Animal {
public:
  void Eat() { cout << "Eating" << endl; }
};

class Dog : public Animal {
public:
  void Bark() { cout << "Barking" << endl; }
};

class Puppy : public Dog {
public:
  void Weep() { cout << "Weeping" << endl; }
};

// Hierarchical :
class Cat : public Animal {
public:
  void Meow() { cout << "Meow" << endl; }
};

// Multiple :
class Camera {
public:
  void Click() { cout << "Photo clicked" << endl; }
};

class Phone {
public:
  void Call() { cout << "Calling" << endl; }
};

class SmartPhone : public Camera, public Phone {};

// Diamond with virtual inheritance :
class Person {
public:
  string name;

  Person(string n) {
    name = n;
    cout << "Person constructor" << endl;
  }
};

class Student : virtual public Person {
public:
  Student(string n) : Person(n) { cout << "Student constructor" << endl; }
};

class Employee : virtual public Person {
public:
  Employee(string n) : Person(n) { cout << "Employee constructor" << endl; }
};

class Intern : public Student, public Employee {
public:
  Intern(string n) : Person(n), Student(n), Employee(n) {
    cout << "Intern constructor" << endl;
  }
};

void Demo() {
  Heading("T17 : Types of Inheritance, Diamond Problem");
  Puppy p;
  p.Eat();
  p.Bark();
  p.Weep();

  Cat c;
  c.Eat();
  c.Meow();

  SmartPhone s;
  s.Click();
  s.Call();

  Intern i("Riya"); // Person constructor runs only once
  cout << "Intern name : " << i.name << endl; // not ambiguous now
  Line();
}

} // namespace T17

// T18 : Polymorphism 1 : Compile Time (Static Binding / Early Binding)
// Polymorphism : Ek naam, kai roop.
// Compile time : Compiler pehle se decide kar leta hai kaunsa function chalega.
//  1. Function Overloading : same naam, parameters alag (number, type, order).
//     Sirf return type alag hone se overloading nahi hoti.
//  2. Operator Overloading : T12
//  3. Templates : T13
namespace T18 {

class Calculator {
public:
  int Add(int a, int b) { return a + b; }

  int Add(int a, int b, int c) { return a + b + c; }

  double Add(double a, double b) { return a + b; }

  string Add(string a, string b) { return a + b; }

  // double Add(int a, int b); // Error : only return type differs
};

void Demo() {
  Heading("T18 : Compile Time Polymorphism");
  Calculator c;
  cout << c.Add(2, 3) << endl;
  cout << c.Add(2, 3, 4) << endl;
  cout << c.Add(2.5, 3.5) << endl;
  cout << c.Add(string("Code"), string("Blocks")) << endl;
  Line();
}

} // namespace T18

// T19 : Function Overriding
// Child class parent ke function ko SAME naam aur SAME parameters ke saath
// dobara likhe, apna version dene ke liye.
//
// Overloading vs Overriding :
//   Overloading : same class (ya scope), parameters alag, compile time.
//   Overriding  : parent-child mein, signature same, inheritance zaroori.
//                 virtual ke saath ho toh run time polymorphism (T20).
//
// Parent ka version child se call karna ho : Vehicle::Start()
// Name Hiding : Child mein ek bhi Start naam ka function likha, toh parent
// ke saare Start (overloads bhi) hide ho jate hain. Wapas lane ke liye :
// using Vehicle::Start;
namespace T19 {

class Vehicle {
public:
  void Start() { cout << "Vehicle starts" << endl; }

  void Start(int key) { cout << "Vehicle starts with key " << key << endl; }

  void Stop() { cout << "Vehicle stops" << endl; }
};

class Bike : public Vehicle {
public:
  // Overriding (technically "redefining" since it is not virtual)
  void Start() { cout << "Bike starts with a kick" << endl; }
};

class Car : public Vehicle {
public:
  using Vehicle::Start; // parent ke overloads wapas visible

  void Start() {
    Vehicle::Start(); // parent ka version bhi chalao
    cout << "Car starts with a button" << endl;
  }
};

void Demo() {
  Heading("T19 : Function Overriding, Name Hiding");
  Bike b;
  b.Start();          // Bike version
  b.Vehicle::Start(); // parent version, explicitly
  // b.Start(42); // Error : name hiding, Start(int) is hidden in Bike
  b.Stop(); // not overridden, so parent version

  Car c;
  c.Start();
  c.Start(42); // works because of using Vehicle::Start

  // Problem : parent pointer, child object
  Vehicle *v = &b;
  v->Start(); // prints "Vehicle starts" !!! Static binding.
  // Pointer ka type dekh ke function chuna gaya, object ka nahi.
  // Solution : virtual (next topic)
  Line();
}

} // namespace T19

// T20 : Polymorphism 2 : Run Time (Dynamic Binding / Late Binding)
// virtual function : Parent mein virtual likh do, toh parent pointer/reference
// se call karne pe OBJECT ka type dekh ke function chalega, pointer ka nahi.
// Ye decision run time pe hota hai.
//
// Kaise hota hai (vtable / vptr) :
//  1. Jis class mein virtual function hai, uski ek vtable banti hai :
//     function pointers ki table.
//  2. Us class ke har object mein ek hidden pointer vptr hota hai jo apni
//     class ki vtable ko point karta hai (isliye sizeof badh jata hai).
//  3. v->Start() : vptr se vtable, vtable se sahi function.
//
// override : (C++11) compiler check karega ki sach mein parent ka virtual
//            function override ho raha hai. Typo pakad leta hai.
// final    : Is function ko aage koi override nahi kar sakta.
//            class X final : is class se koi inherit nahi kar sakta.
// Constructor virtual nahi ho sakta. Static functions virtual nahi hote.
namespace T20 {

class Vehicle {
public:
  virtual void Start() { cout << "Vehicle starts" << endl; }

  void Info() { // non virtual
    cout << "Vehicle info" << endl;
  }

  virtual ~Vehicle() {}
};

class Bike : public Vehicle {
public:
  void Start() override { cout << "Bike starts with a kick" << endl; }

  void Info() { // hides, does not override (no virtual in parent)
    cout << "Bike info" << endl;
  }
};

class Car : public Vehicle {
public:
  void Start() override final { cout << "Car starts with a button" << endl; }
  // void Strat() override {} // Error : typo pakda gaya, Strat is not virtual
};

class SportsCar final : public Car {
public:
  // void Start() override {} // Error : Start is final in Car
};

// class Hyper : public SportsCar {}; // Error : SportsCar is final

class NoVirtual {
  int x;
};

class WithVirtual {
  int x;

public:
  virtual void F() {}
  virtual ~WithVirtual() {}
};

// Reference se bhi polymorphism kaam karta hai :
void Drive(Vehicle &v) { v.Start(); }

void Demo() {
  Heading("T20 : Run Time Polymorphism, virtual");
  Bike b;
  Car c;
  Vehicle *v = &b;
  v->Start(); // Bike starts : object ka type dekha
  v->Info();  // Vehicle info : Info virtual nahi hai
  v = &c;
  v->Start();
  Drive(b);
  Drive(c);

  // Real use : alag alag objects ek hi list mein, ek hi loop
  vector<Vehicle *> garage = {new Bike(), new Car(), new SportsCar(),
                              new Vehicle()};
  for (auto x : garage) {
    x->Start();
  }
  for (auto x : garage) {
    delete x;
  }

  cout << "sizeof(NoVirtual) = " << sizeof(NoVirtual)
       << ", sizeof(WithVirtual) = " << sizeof(WithVirtual) << " (extra = vptr)"
       << endl;
  Line();
}

} // namespace T20

// T21 : Virtual Destructor
// Parent pointer se child object delete kiya : delete v;
// Agar parent ka destructor virtual nahi hai toh sirf parent ka destructor
// chalega, child ka nahi -> child ki memory leak (aur ye undefined behaviour
// hai). Rule : Jis class se inherit karna hai (aur jisme virtual function hai),
// uska destructor hamesha virtual banao.
namespace T21 {

class BaseBad {
public:
  ~BaseBad() { cout << "BaseBad destructor" << endl; }
};

class ChildBad : public BaseBad {
public:
  int *a = new int[1000];

  ~ChildBad() {
    cout << "ChildBad destructor (memory freed)" << endl;
    delete[] a;
  }
};

class BaseGood {
public:
  virtual ~BaseGood() { cout << "BaseGood destructor" << endl; }
};

class ChildGood : public BaseGood {
public:
  int *a = new int[1000];

  ~ChildGood() {
    cout << "ChildGood destructor (memory freed)" << endl;
    delete[] a;
  }
};

void Demo() {
  Heading("T21 : Virtual Destructor");
  BaseBad *p = new ChildBad();
  delete p; // only BaseBad destructor : ChildBad leaks 1000 ints
  Line();
  BaseGood *q = new ChildGood();
  delete q; // ChildGood, then BaseGood
  Line();
}

} // namespace T21

// T22 : Abstraction
// Sirf "kya karta hai" dikhao, "kaise karta hai" chhupao.
// (Car chalane ke liye steering aur brake chahiye, engine ka andar ka
// mechanism nahi.)
// Encapsulation : data hide karna (private).
// Abstraction   : implementation hide karna (interface dikhana).
//
// Pure virtual function : virtual double Area() = 0;
//   Iski body nahi hoti, har child ko isko override karna hi padega.
// Abstract class : Jisme kam se kam ek pure virtual function ho.
//   Iska object nahi ban sakta, par pointer/reference ban sakta hai.
//   Constructor, data members, normal functions ho sakte hain.
// Agar child ne saare pure virtual override nahi kiye, toh child bhi abstract.
// Interface : Class jisme sirf pure virtual functions hon (Java ka interface).
namespace T22 {

class Printable { // Interface
public:
  virtual void Print() const = 0;
  virtual ~Printable() {}
};

class Shape : public Printable { // Abstract class
protected:
  string name;

public:
  Shape(string n) { name = n; }

  virtual double Area() const = 0;
  virtual double Perimeter() const = 0;

  // Normal function in an abstract class, uses the pure virtual ones :
  void Print() const override {
    cout << name << " : area " << Area() << ", perimeter " << Perimeter()
         << endl;
  }
};

class Circle : public Shape {
  double r;

public:
  Circle(double x) : Shape("Circle") { r = x; }

  double Area() const override { return 3.14159 * r * r; }

  double Perimeter() const override { return 2 * 3.14159 * r; }
};

class Rectangle : public Shape {
  double l;
  double b;

public:
  Rectangle(double x, double y) : Shape("Rectangle") {
    l = x;
    b = y;
  }

  double Area() const override { return l * b; }

  double Perimeter() const override { return 2 * (l + b); }
};

class Square : public Rectangle {
public:
  Square(double x) : Rectangle(x, x) { name = "Square"; }
};

// Function ko sirf Shape ka interface pata hai, kaunsi shape hai nahi.
double TotalArea(const vector<Shape *> &v) {
  double s = 0;
  for (auto x : v) {
    s = s + x->Area();
  }
  return s;
}

void Demo() {
  Heading("T22 : Abstraction");
  // Shape s("x"); // Error : cannot create object of an abstract class
  vector<Shape *> v = {new Circle(1), new Rectangle(2, 3), new Square(4)};
  for (auto x : v) {
    x->Print();
  }
  cout << "Total area : " << TotalArea(v) << endl;
  for (auto x : v) {
    delete x;
  }
  Line();
}

} // namespace T22

/* ===================================================================== */
/*                       PART C : GOOD TO KNOW                           */
/* ===================================================================== */

// T23 : Object Slicing, Upcasting, Downcasting
// Upcasting   : Child -> Parent (pointer/reference). Safe, automatic.
// Object Slicing : Child OBJECT ko parent OBJECT mein copy kiya (by value),
//   toh child wala hissa kat jata hai, virtual bhi parent wala chalega.
//   Isliye polymorphism ke liye pointer ya reference use karo.
// Downcasting : Parent -> Child. Risky. dynamic_cast check karta hai :
//   sahi type hai toh pointer, warna nullptr. (Class polymorphic honi chahiye,
//   yaani kam se kam ek virtual function.)
namespace T23 {

class Animal {
public:
  virtual void Speak() { cout << "Some sound" << endl; }

  virtual ~Animal() {}
};

class Dog : public Animal {
public:
  void Speak() override { cout << "Woof" << endl; }

  void Fetch() { cout << "Dog fetches the ball" << endl; }
};

class Cat : public Animal {
public:
  void Speak() override { cout << "Meow" << endl; }
};

void SpeakByValue(Animal a) { // slicing
  a.Speak();
}

void SpeakByRef(Animal &a) { a.Speak(); }

void Demo() {
  Heading("T23 : Object Slicing, Upcasting, Downcasting");
  Dog d;
  SpeakByValue(d); // Some sound : sliced
  SpeakByRef(d);   // Woof

  Animal *a = new Cat(); // upcasting
  Animal *b = new Dog();
  for (auto x : {a, b}) {
    Dog *p = dynamic_cast<Dog *>(x); // downcasting with a check
    if (p == nullptr) {
      cout << "Not a dog" << endl;
    } else {
      p->Fetch();
    }
  }
  delete a;
  delete b;
  Line();
}

} // namespace T23

// T24 : Composition vs Inheritance
// Inheritance : "is-a"  : Car is a Vehicle.
// Composition : "has-a" : Car has an Engine. Engine ek member object hai.
// Rule of thumb : Jab tak is-a sach mein na ho, composition prefer karo.
// Member objects ke constructor pehle chalte hain (declaration order mein),
// phir class ka apna constructor. Destructor ulta.
namespace T24 {

class Engine {
public:
  int hp;

  Engine(int h) {
    hp = h;
    cout << "Engine constructor" << endl;
  }

  ~Engine() { cout << "Engine destructor" << endl; }

  void Start() { cout << "Engine with " << hp << " hp started" << endl; }
};

class Car {
private:
  Engine engine; // has-a

public:
  string name;

  Car(string n, int h) : engine(h) {
    name = n;
    cout << "Car constructor" << endl;
  }

  ~Car() { cout << "Car destructor" << endl; }

  void Start() {
    cout << name << " : ";
    engine.Start();
  }
};

void Demo() {
  Heading("T24 : Composition (has-a)");
  {
    Car c("Thar", 150);
    c.Start();
  }
  Line();
}

} // namespace T24

// T25 : Smart Pointers
// Raw pointer (new) ke saath delete bhoolna = memory leak.
// Smart pointer ek class hai jiske destructor mein delete likha hai, toh
// scope khatam hote hi memory apne aap free (RAII : Resource Acquisition Is
// Initialisation : resource constructor mein lo, destructor mein chhodo).
// unique_ptr : Ek hi owner. Copy nahi ho sakta, sirf move.
// shared_ptr : Kai owners. Reference count rakhta hai, last owner jaane pe
//              delete.
namespace T25 {

class Car {
public:
  string name;

  Car(string n) {
    name = n;
    cout << name << " created" << endl;
  }

  ~Car() { cout << name << " destroyed" << endl; }
};

void Demo() {
  Heading("T25 : Smart Pointers");
  {
    unique_ptr<Car> a = make_unique<Car>("Unique Swift");
    cout << a->name << endl;
    // unique_ptr<Car> b = a; // Error : cannot copy
    unique_ptr<Car> b = std::move(a); // ownership transferred
    if (a == nullptr) {
      cout << "a is empty now" << endl;
    }
  } // Unique Swift destroyed here, no delete needed

  shared_ptr<Car> p = make_shared<Car>("Shared Nexon");
  {
    shared_ptr<Car> q = p;
    cout << "Owners : " << p.use_count() << endl; // 2
  }
  cout << "Owners : " << p.use_count() << endl; // 1
  Line();
}

} // namespace T25

int main() {
  // Part A : Classes and Objects
  T01::Demo();
  T02::Demo();
  T03::Demo();
  T04::Demo();
  T05::Demo();
  T06::Demo();
  T07::Demo();
  Line();
  T08::Demo();
  T09::Demo();
  T10::Demo();
  T11::Demo();
  T12::Demo();
  T13::Demo();

  // Part B : Four Pillars
  T14::Demo();
  T15::Demo();
  T16::Demo();
  T17::Demo();
  T18::Demo();
  T19::Demo();
  T20::Demo();
  T21::Demo();
  T22::Demo();

  // Part C : Good to know
  T23::Demo();
  T24::Demo();
  T25::Demo();
  return 0;
}

/*
 * Interview Questions (one line answers) :
 *
 * 1. Class vs Object ?
 *    Class blueprint hai (memory nahi leti), object uska instance hai (memory
 * leta hai).
 * 2. struct vs class ?
 *    Same, bas struct default public, class default private.
 * 3. Four pillars ?
 *    Encapsulation, Abstraction, Inheritance, Polymorphism.
 * 4. Encapsulation vs Abstraction ?
 *    Encapsulation data ko hide/bundle karta hai (private + functions),
 *    Abstraction implementation ko hide karta hai (sirf interface dikhata hai).
 * 5. Constructor ka return type ?
 *    Kuch nahi. Constructor overload ho sakta hai, virtual nahi ho sakta.
 * 6. Destructor overload ho sakta hai ? virtual ?
 *    Overload nahi. Virtual ho sakta hai aur base class mein hona chahiye.
 * 7. Copy constructor ka parameter reference kyun ?
 *    By value lene ke liye copy banani padegi, jo phir copy constructor call
 * karegi : infinite recursion.
 * 8. Shallow vs Deep copy ?
 *    Shallow pointer copy karta hai (same memory), deep nayi memory banake data
 * copy karta hai.
 * 9. Copy constructor vs copy assignment ?
 *    Constructor : naya object ban raha hai (Car b = a;). Assignment : dono
 * pehle se bane hain (b = a;).
 * 10. Rule of Three / Five ?
 *    Destructor, copy constructor, copy assignment (+ move constructor, move
 * assignment) : ek chahiye toh sab likho.
 * 11. this pointer kya hai ?
 *    Current object ka address. Static functions mein nahi hota.
 * 12. static data member ?
 *    Class ki ek hi copy, sab objects share karte hain.
 * 13. friend function ?
 *    Non member function jo private access kar sakta hai. One way, not
 * inherited.
 * 14. Kaunse operators overload nahi hote ?
 *    ::  .  .*  ?:  sizeof
 * 15. Overloading vs Overriding ?
 *    Overloading : same scope, alag parameters, compile time.
 *    Overriding : parent-child, same signature, virtual ke saath run time.
 * 16. Static vs Dynamic binding ?
 *    Static : compile time, pointer ka type. Dynamic : run time, object ka type
 * (virtual).
 * 17. vtable aur vptr ?
 *    vtable : class ke virtual functions ki table. vptr : har object mein
 * hidden pointer us table ka.
 * 18. Pure virtual function / Abstract class ?
 *    virtual f() = 0; jis class mein ek bhi ho wo abstract, uska object nahi
 * banta.
 * 19. Virtual destructor kyun ?
 *    Base pointer se derived object delete karne pe derived ka destructor bhi
 * chale.
 * 20. Diamond problem ?
 *    Multiple inheritance mein grandparent ki do copies; virtual inheritance se
 * ek copy.
 * 21. Object slicing ?
 *    Derived object ko base object mein by value copy karne pe derived part kat
 * jata hai.
 * 22. Constructor / destructor order in inheritance ?
 *    Constructor : base -> derived. Destructor : derived -> base.
 * 23. Can a constructor be private ?
 *    Haan : Singleton pattern mein, taaki bahar se object na ban sake.
 * 24. Empty class ka size ?
 *    1 byte, taaki har object ka alag address ho.
 * 25. Composition vs Inheritance ?
 *    has-a vs is-a. Jab is-a sach na ho, composition use karo.
 */
