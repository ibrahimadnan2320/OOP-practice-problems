#include <iostream>
#include <string>
using namespace std;

class acc {
private:
    string owner;
    int bal;

public:
    // Default constructor: initializes empty/default state
    acc() {
        owner = "None";
        bal = 0;
    }

    // Parameterized constructor: initializes with provided owner and balance
    acc(string a, int b) {
        owner = a;
        bal = b;
    }

    // Copy constructor: takes const reference to avoid copies/recursion and keep source unchanged
    acc(const acc &obj) {
        owner = obj.owner;
        bal = obj.bal;
    }

    // Friend function declaration: standalone function allowed to access private members of acc
    friend void show(acc &fobj, int bonus);
};

// Friend function definition: no 'acc::' prefix and no 'friend' keyword here
void show(acc &fobj, int bonus) {
    // Removed 'bonus = 50;' so the caller's passed bonus value is actually used
    cout << "Owner Name : " << fobj.owner;
    cout << "\nBalance : " << fobj.bal + bonus << "\n";
}

int main() {
    acc a1;                      // Calls default constructor ("None", 0)
    acc a2("Ibrahim", 200);      // Calls parameterized constructor
    acc a3(a2);                  // Calls copy constructor

    // Friend functions are non-member functions, so call directly as show(obj, bonus)
    show(a1, 0);
    show(a2, 50);
    show(a3, 100);

    return 0;
}
