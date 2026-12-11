#include <iostream>
#include <string>
using namespace std;

// Base class (top of the hierarchy)
class Device {
protected:
    // protected lets child/derived classes access 'brand' directly,
    // while keeping it hidden from outside main()
    string brand;

public:
    // Base constructor initializes 'brand'
    Device(string b) {
        brand = b;
    }

    void showBrand() const {
        cout << "Brand: " << brand << "\n";
    }
};

// Level 1 derived class: inherits publicly from Device (Single inheritance)
class Phone : public Device {
private:
    int battery; // Specific to Phone

public:
    // Passes 'b' up to the Device constructor using an initializer list,
    // and initializes 'battery' for Phone
    Phone(string b, int bat) : Device(b) {
        battery = bat;
    }

    void showPhone() const {
        showBrand(); // Reuses Device's function
        cout << "Battery: " << battery << "%\n";
    }
};

// Level 2 derived class: inherits from Phone (Multi level inheritance: Device -> Phone -> SmartPhone)
class SmartPhone : public Phone {
private:
    string os; // Specific to SmartPhone

public:
    // Passes 'b' and 'bat' up to Phone's constructor, then sets 'os'
    SmartPhone(string b, int bat, string o) : Phone(b, bat) {
        os = o;
    }

    void showAll() const {
        showPhone(); // Reuses Phone's function (which also calls showBrand())
        cout << "OS: " << os << "\n";
    }
};

int main() {
    // Constructor order runs top-down: Device -> Phone -> SmartPhone
    SmartPhone sp("Samsung", 85, "Android");
    sp.showAll();

    return 0;
}
