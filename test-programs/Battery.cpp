#include <iostream>
using namespace std;

class Battery {
protected:
    float voltage;

public:
    Battery(float v) {
        voltage = v;
    }

    virtual void charge() {
        cout << "Battery charging\n";
    }

    virtual ~Battery() {}
};

class FastBattery : public Battery {
public:
    FastBattery(float v) : Battery(v) {}

    void charge() override {
        cout << "Fast charging\n";
    }

    float getVoltage() {
        return voltage;
    }
};

int main() {
    Battery* b = new FastBattery(48);
    b->charge();
    delete b;
    return 0;
}
