// Vjezba 8, zadatak 5: napisite klase Account, SavingsAccount i CurrentAccount iznad funkcija.

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ovdje napisite klase

class Account {
private:
    double stanje;

protected:
    string ime;

    void change(double amount) {
        stanje += amount;
    }

public:
    Account(string i, double s) {
        ime = i;
        stanje = s;
    }

    virtual ~Account() {}

    double get_stanje() const {
        return stanje;
    }

    virtual bool withdraw(double amount) {
        if (stanje - amount < 0) {
            return false;
        }

        change(-amount);
        return true;
    }

    virtual void month_end() {}

    void print() const {
        cout << ime << ": " << stanje << endl;
    }
};

class SavingsAccount : public Account {
private:
    double kamata;

public:
    SavingsAccount(string i, double s, double k)
        : Account(i, s) {
        kamata = k;
    }

    void month_end() override {
        change(get_stanje() * kamata);
    }
};

class CurrentAccount : public Account {
private:
    double minus;

public:
    CurrentAccount(string i, double s, double m)
        : Account(i, s) {
        minus = m;
    }

    bool withdraw(double amount) override {
        if (get_stanje() - amount < -minus) {
            return false;
        }

        change(-amount);
        return true;
    }
};

void end_by_value(Account a) { a.month_end(); }
void end_by_ref(Account& a) { a.month_end(); }

int main()
{
    // SavingsAccount: vlasnik, pocetno stanje, kamatna stopa
    SavingsAccount ana("Ana", 1000, 0.01);
    // CurrentAccount: vlasnik, pocetno stanje, dopusteni minus
    CurrentAccount marko("Marko", 100, 500);

    std::vector<Account*> accounts = {&ana, &marko};

    for (Account* a : accounts)
        std::cout << a->withdraw(300) << ' ';
    std::cout << '\n';
    for (Account* a : accounts)
        a->print();

    end_by_value(ana);
    ana.print();
    end_by_ref(ana);
    ana.print();
    return 0;
}

/*
Ocekivani ispis:

    1 1
    Ana: 700
    Marko: -200
    Ana: 700
    Ana: 707
*/