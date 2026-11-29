// Vjezba 8, zadatak 3: napisite klase Vehicle, Car i Truck iznad main.

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ovdje napisite klase

class Vehicle {
protected:
    string ime;
    double kilometri;
    double potrosnja;

public:
    Vehicle(string i, double k, double p) {
        ime = i;
        kilometri = k;
        potrosnja = p;
    }

    virtual ~Vehicle() {}

    virtual double consumption() const {
        return potrosnja;
    }

    double fuel() const {
        return kilometri * consumption() / 100;
    }

    virtual void print() const {
        cout << ime << ": " << fuel() << " l";
    }
};

class Car : public Vehicle {
private:
    bool eco;

public:
    Car(string i, double k, double p, bool e)
        : Vehicle(i, k, p) {
        eco = e;
    }

    double consumption() const override {
        if (eco == true) {
            return Vehicle::consumption() * 0.8;
        }
        else {
            return Vehicle::consumption();
        }
    }
};

class Truck : public Vehicle {
private:
    int teret;

public:
    Truck(string i, double k, double p, int t)
        : Vehicle(i, k, p) {
        teret = t;
    }

    double consumption() const override {
        return Vehicle::consumption() + 2 * teret;
    }

    void print() const override {
        Vehicle::print();
        cout << " (teret " << teret << " t)";
    }
};

int main()
{
    // Car: ime, kilometri, osnovna potrosnja (l/100 km), eco nacin
    Car clio("Clio", 200, 6.0, false);
    Car yaris("Yaris", 200, 6.0, true);
    // Truck: ime, kilometri, osnovna potrosnja (l/100 km), teret u tonama
    Truck iveco("Iveco", 300, 20.0, 5);

    std::vector<Vehicle*> fleet = {&clio, &yaris, &iveco};

    double total = 0;
    for (Vehicle* v : fleet) {
        v->print();
        std::cout << '\n';
        total += v->fuel();
    }
    std::cout << "ukupno: " << total << " l\n";
    return 0;
}

/*
Ocekivani ispis:

    Clio: 12 l
    Yaris: 9.6 l
    Iveco: 90 l (teret 5 t)
    ukupno: 111.6 l
*/