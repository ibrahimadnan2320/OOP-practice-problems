/*
===============================================================================
OOP MIDTERM MASTER SYNTAX & SHORT EXAMPLE REFERENCE (C++)
===============================================================================
How to use this file:
- Each section shows: (1) Core Syntax + Easy Comments, and (2) A Short Runnable Example.
- Note: For a clean single-file reference, example helper classes/functions are wrapped
  in small namespaces (e.g., ex_pf, ex_t01 ... ex_t18) so identifiers never clash
  when compiling everything together. In an exam, write normal top-level classes/functions.
===============================================================================
*/

#include <iostream>
#include <string>
using namespace std;

// ============================================================================
// PF CONCEPTS (Functions, 1D/2D Arrays, Pointers, Pass-by-Value/Ref, Structs)
// ============================================================================
namespace ex_pf {

// 1. Functions: Declaration (prototype), Definition, Calling
int addTwo(int a, int b); // Declaration / prototype

int addTwo(int a, int b) { // Definition
    return a + b;
}

// Pass by value (copies data) vs Pass by reference (aliases original variable)
void passByValue(int x) { x = 999; }
void passByRef(int &x)  { x = 999; }

// Nested struct + struct passed/returned by reference/value
struct Address {
    string city;
    int zip;
};

struct Profile {
    string name;
    Address addr; // Nested struct
};

void printProfile(const Profile &p) { // Read-only reference (fast + safe)
    cout << p.name << " (" << p.addr.city << ", " << p.addr.zip << ")\n";
}

void runPF() {
    // Function call
    cout << "Sum: " << addTwo(3, 4) << "\n";

    // Pass by value vs reference
    int val = 10;
    passByValue(val); // val is still 10
    passByRef(val);   // val becomes 999
    cout << "After ref: " << val << "\n";

    // 1D Array traversal & search
    int nums[4] = {12, 25, 7, 40};
    for (int i = 0; i < 4; i++) {
        if (nums[i] == 25) cout << "Found 25 at index " << i << "\n";
    }

    // 2D Array (rows x cols)
    int grid[2][2] = {{1, 2}, {3, 4}};
    cout << "Grid[1][0]: " << grid[1][0] << "\n";

    // Pointers, address-of (&), dereference (*), array decay & pointer arithmetic
    int *ptr = nums; // Array decays to pointer to first element (&nums[0])
    cout << "First via ptr: " << *ptr << ", Second: " << *(ptr + 1) << "\n";

    // Struct & nested struct
    Profile pr{"Ibrahim", {"Lahore", 54000}};
    printProfile(pr);
}
} // namespace ex_pf

// ============================================================================
// TOPIC 1: Classes and Objects
// ============================================================================
// Syntax:
// class ClassName {
//     // members (default is private in a class)
// };
// ClassName obj; // creates an object
namespace ex_t01 {
class Student {
public:
    string name;
    int marks;

    void show() {
        cout << "[T1] " << name << " -> " << marks << "\n";
    }
};

void run() {
    Student s1; // Object creation
    s1.name = "Ali";
    s1.marks = 88;
    s1.show();
}
} // namespace ex_t01

// ============================================================================
// TOPIC 2: Access Specifiers (public, private, protected)
// ============================================================================
// Syntax:
// public:    accessible anywhere outside the class
// private:   accessible ONLY inside this class (and friends)
// protected: accessible inside this class AND derived (child) classes
namespace ex_t02 {
class Account {
private:
    double balance = 100.0; // Hidden from outside & derived classes
protected:
    string tier = "Standard"; // Accessible in derived classes
public:
    string owner = "User";    // Accessible everywhere
    double getBalance() { return balance; }
};

class VipAccount : public Account {
public:
    void showTier() {
        cout << "[T2] " << owner << " | Tier: " << tier << "\n";
        // balance is private in Account -> cannot access directly here
    }
};

void run() {
    VipAccount v;
    v.showTier();
    cout << "[T2] Balance: " << v.getBalance() << "\n";
}
} // namespace ex_t02

// ============================================================================
// TOPIC 3: Constructors (Default, Parameterized, Overloaded, Initializer List)
// ============================================================================
// Syntax:
// ClassName() {}                          // Default constructor (no params)
// ClassName(int x) : member(x) {}         // Parameterized + initializer list
// Note: Same name as class, NO return type (not even void).
namespace ex_t03 {
class Book {
    string title;
    int pages;
public:
    Book() : title("Untitled"), pages(0) {}               // Default
    Book(string t, int p) : title(t), pages(p) {}         // Parameterized + init list
    void show() { cout << "[T3] " << title << " (" << pages << "p)\n"; }
};

void run() {
    Book b1;
    Book b2("C++ Guide", 320);
    b1.show();
    b2.show();
}
} // namespace ex_t03

// ============================================================================
// TOPIC 4: Destructors
// ============================================================================
// Syntax:
// ~ClassName() { // cleanup code }
// Note: Starts with '~', no parameters, no return type, called automatically
// when object goes out of scope (or is deleted).
namespace ex_t04 {
class Temp {
public:
    Temp()  { cout << "[T4] Created\n"; }
    ~Temp() { cout << "[T4] Destroyed\n"; }
};

void run() {
    Temp t; // Destroyed automatically at the end of run()
}
} // namespace ex_t04

// ============================================================================
// TOPIC 5: this Pointer
// ============================================================================
// Syntax:
// this->member = parameter; // Disambiguates same-named parameter & member
// return *this;             // Returns current object (enables method chaining)
namespace ex_t05 {
class Counter {
    int count = 0;
public:
    Counter& setCount(int count) {
        this->count = count; // 'this->count' is member, 'count' is parameter
        return *this;        // Allows chaining
    }
    Counter& inc() {
        this->count++;
        return *this;
    }
    void show() { cout << "[T5] Count: " << count << "\n"; }
};

void run() {
    Counter c;
    c.setCount(5).inc().inc().show(); // Prints 7
}
} // namespace ex_t05

// ============================================================================
// TOPIC 6: Static Data Member and Static Member Function
// ============================================================================
// Syntax:
// Inside class:  static int count;
// Outside class: int ClassName::count = 0; // REQUIRED definition!
// Static fn:     static int getCount() { return count; } // Can only use static members
namespace ex_t06 {
class Item {
public:
    static int totalItems; // Declaration
    Item() { totalItems++; }
    static int getTotal() { return totalItems; }
};
int Item::totalItems = 0; // Definition outside class

void run() {
    Item a, b;
    cout << "[T6] Total: " << Item::getTotal() << "\n"; // Call via ClassName::
}
} // namespace ex_t06

// ============================================================================
// TOPIC 7: Encapsulation
// ============================================================================
// Syntax:
// Keep data private/protected; expose controlled public getters/setters with validation.
namespace ex_t07 {
class Thermostat {
private:
    int tempC = 22;
public:
    void setTemp(int t) {
        if (t >= 10 && t <= 40) tempC = t; // Validation rule
    }
    int getTemp() { return tempC; }
};

void run() {
    Thermostat th;
    th.setTemp(25);
    th.setTemp(200); // Ignored due to validation
    cout << "[T7] Temp: " << th.getTemp() << "C\n";
}
} // namespace ex_t07

// ============================================================================
// TOPIC 8: Copy Constructor
// ============================================================================
// Syntax:
// ClassName(const ClassName &other) { // copy fields from other }
// Note: MUST take parameter by reference (&) to avoid infinite recursion!
namespace ex_t08 {
class Point {
public:
    int x, y;
    Point(int x, int y) : x(x), y(y) {}
    Point(const Point &p) : x(p.x), y(p.y) {
        cout << "[T8] Copy constructor called\n";
    }
};

void run() {
    Point p1(3, 4);
    Point p2(p1); // Invokes copy constructor
    cout << "[T8] p2: " << p2.x << ", " << p2.y << "\n";
}
} // namespace ex_t08

// ============================================================================
// TOPIC 9: Deep Copy and Shallow Copy
// ============================================================================
// Shallow copy: copies pointer address -> both objects share same heap memory
//               (dangerous with delete: double free / dangling pointer).
// Deep copy:    allocates NEW heap memory and copies the VALUE inside it.
namespace ex_t09 {
class IntBox {
    int *data;
public:
    IntBox(int v) {
        data = new int(v);
    }
    // Deep Copy Constructor
    IntBox(const IntBox &other) {
        data = new int(*other.data); // New memory + copy value
    }
    // Destructor frees heap memory
    ~IntBox() {
        delete data;
    }
    void setVal(int v) { *data = v; }
    int getVal() const { return *data; }
};

void run() {
    IntBox b1(50);
    IntBox b2 = b1; // Deep copy
    b2.setVal(99);
    cout << "[T9] b1=" << b1.getVal() << ", b2=" << b2.getVal() << "\n";
}
} // namespace ex_t09

// ============================================================================
// TOPIC 10: Friend Function and Friend Classes
// ============================================================================
// Syntax:
// friend ReturnType funcName(ClassName &obj); // Non-member function with private access
// friend class OtherClass;                   // Entire OtherClass can access private members
namespace ex_t10 {
class Box {
private:
    int secret = 77;
    friend void revealSecret(const Box &b);
    friend class Inspector;
};

void revealSecret(const Box &b) {
    cout << "[T10] Friend fn sees: " << b.secret << "\n";
}

class Inspector {
public:
    void inspect(const Box &b) {
        cout << "[T10] Friend class sees: " << b.secret << "\n";
    }
};

void run() {
    Box b;
    revealSecret(b);
    Inspector ins;
    ins.inspect(b);
}
} // namespace ex_t10

// ============================================================================
// TOPIC 11: const Objects and const Member Functions
// ============================================================================
// Syntax:
// const ClassName obj;              // Cannot call non-const member functions on obj
// ReturnType fn() const { ... }     // Promises not to modify member variables
namespace ex_t11 {
class Config {
    int port;
public:
    Config(int p) : port(p) {}
    int getPort() const { return port; } // const member function
    void setPort(int p) { port = p; }    // non-const member function
};

void run() {
    const Config cfg(8080);
    cout << "[T11] Port: " << cfg.getPort() << "\n";
    // cfg.setPort(3000); // ERROR: cannot call non-const method on const object
}
} // namespace ex_t11

// ============================================================================
// TOPIC 12: Dynamic Memory Allocation (new / delete)
// ============================================================================
// Syntax:
// int *p = new int(10);      delete p;    // Single object/primitive
// int *arr = new int[5];     delete[] arr; // Dynamic array (ALWAYS use delete[])
namespace ex_t12 {
void run() {
    int *p = new int(42);
    int *arr = new int[3]{1, 2, 3};

    cout << "[T12] *p=" << *p << ", arr[2]=" << arr[2] << "\n";

    delete p;
    delete[] arr;
    p = nullptr;
    arr = nullptr;
}
} // namespace ex_t12

// ============================================================================
// TOPIC 13: Inheritance
// ============================================================================
// Syntax:
// class Derived : public Base { // inherits public/protected members of Base
// };
namespace ex_t13 {
class Animal {
public:
    void eat() { cout << "[T13] Eating...\n"; }
};

class Dog : public Animal {
public:
    void bark() { cout << "[T13] Barking!\n"; }
};

void run() {
    Dog d;
    d.eat();
    d.bark();
}
} // namespace ex_t13

// ============================================================================
// TOPIC 14: Types of Inheritance
// ============================================================================
// 1. Single:       B : A
// 2. Multilevel:   C : B (where B : A)
// 3. Multiple:     C : A, B
// 4. Hierarchical: B : A and C : A
// 5. Hybrid:       Combination of 2+ types above
namespace ex_t14 {
class A { public: void aFn() { cout << "[T14] A "; } };
class B { public: void bFn() { cout << "[T14] B "; } };
class C : public A, public B { // Multiple inheritance example
public:
    void show() { aFn(); bFn(); cout << "\n"; }
};

void run() {
    C c;
    c.show();
}
} // namespace ex_t14

// ============================================================================
// TOPIC 15: Constructor and Destructor Order in Inheritance
// ============================================================================
// Rule:
// - Constructors run TOP-DOWN: Base first -> Derived second.
// - Destructors run BOTTOM-UP (reverse): Derived first -> Base second.
namespace ex_t15 {
class Base {
public:
    Base()  { cout << "[T15] Base ctor\n"; }
    ~Base() { cout << "[T15] Base dtor\n"; }
};

class Derived : public Base {
public:
    Derived()  { cout << "[T15] Derived ctor\n"; }
    ~Derived() { cout << "[T15] Derived dtor\n"; }
};

void run() {
    Derived d;
}
} // namespace ex_t15

// ============================================================================
// TOPIC 16: Function Overriding (and virtual for runtime dispatch)
// ============================================================================
// Syntax:
// Base:    virtual void speak() { cout << "Base\n"; }
// Derived: void speak() override { cout << "Derived\n"; }
// Note: Same function name, return type, and parameter list.
namespace ex_t16 {
class Shape {
public:
    virtual void draw() { cout << "[T16] Drawing Shape\n"; }
    virtual ~Shape() {}
};

class Circle : public Shape {
public:
    void draw() override { cout << "[T16] Drawing Circle\n"; }
};

void run() {
    Shape *s = new Circle(); // Base pointer pointing to Derived object
    s->draw();               // Calls Circle::draw() because of 'virtual'
    delete s;
}
} // namespace ex_t16

// ============================================================================
// TOPIC 17: Diamond Problem and Virtual Inheritance
// ============================================================================
// Problem: Derived2 inherits from Left and Right, both of which inherit from Top.
//          Without 'virtual', Top exists TWICE -> ambiguous member access.
// Fix:     Use 'virtual public Top' when Left and Right inherit from Top.
namespace ex_t17 {
class Top {
public:
    int id = 1;
};

class Left  : virtual public Top {};
class Right : virtual public Top {};
class Bottom : public Left, public Right {};

void run() {
    Bottom bot;
    bot.id = 101; // Unambiguous because of virtual inheritance
    cout << "[T17] Bottom id: " << bot.id << "\n";
}
} // namespace ex_t17

// ============================================================================
// TOPIC 18: Composition vs. Inheritance ("has-a" vs. "is-a")
// ============================================================================
// Composition ("has-a"): One class contains an object of another class as a member.
// Inheritance ("is-a"):  One class derives from another class.
namespace ex_t18 {
class Engine {
public:
    void start() { cout << "[T18] Engine started\n"; }
};

class Car { // Car HAS-A Engine (composition)
private:
    Engine engine;
public:
    void drive() {
        engine.start();
        cout << "[T18] Car driving\n";
    }
};

void run() {
    Car car;
    car.drive();
}
} // namespace ex_t18

// ============================================================================
// MAIN RUNNER (Runs all short examples so you can verify compilation)
// ============================================================================
int main() {
    ex_pf::runPF();
    ex_t01::run();
    ex_t02::run();
    ex_t03::run();
    ex_t04::run();
    ex_t05::run();
    ex_t06::run();
    ex_t07::run();
    ex_t08::run();
    ex_t09::run();
    ex_t10::run();
    ex_t11::run();
    ex_t12::run();
    ex_t13::run();
    ex_t14::run();
    ex_t15::run();
    ex_t16::run();
    ex_t17::run();
    ex_t18::run();
    return 0;
}
