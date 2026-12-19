#include <iostream>
using namespace std;

class Motor {
public:
    float speed;

    Motor(float s) {
        speed = s;
    }

    virtual void start() {
        cout << "Motor started\n";
    }

    virtual ~Motor() {}
};

class ElectricMotor : public Motor {
public:
    ElectricMotor(float s) : Motor(s) {}

    void start() override {
        cout << "Electric motor running\n";
    }
};

int main() {
    Motor* m = new ElectricMotor(120);
    m->start();
    delete m;
    return 0;
}
