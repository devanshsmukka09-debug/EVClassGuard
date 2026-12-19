#include <iostream>
using namespace std;

class Charger {
public:
    float current;

    Charger(float c) {
        current = c;
    }

    virtual void charge() {
        cout << "Charging vehicle\n";
    }

    virtual ~Charger() {}
};

class FastCharger : public Charger {
public:
    FastCharger(float c) : Charger(c) {}

    void charge() override {
        cout << "Fast charger active\n";
    }
};

int main() {
    Charger* c = new FastCharger(20);
    c->charge();
    delete c;
    return 0;
}
