// Vjezba 8, zadatak 4: napisite klase Item, Book, Film, Member i Library iznad main.

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ovdje napisite klase

class Item {
protected:
    string naslov;

public:
    Item(string n) {
        naslov = n;
    }

    virtual ~Item() {}

    virtual void print() const {
        cout << naslov;
    }
};

class Book : public Item {
private:
    string autor;

public:
    Book(string n, string a) : Item(n) {
        autor = a;
    }

    void print() const override {
        Item::print();
        cout << " (" << autor << ")";
    }
};

class Film : public Item {
private:
    int minute;

public:
    Film(string n, int m) : Item(n) {
        minute = m;
    }

    void print() const override {
        Item::print();
        cout << " [" << minute << " min]";
    }
};

class Member {
private:
    string ime;
    vector<Item*> items;

public:
    Member(string i) {
        ime = i;
    }

    void add(Item* item) {
        items.push_back(item);
    }

    Item* remove(int index) {
        if (index < 0 || index >= items.size()) {
            return nullptr;
        }

        Item* item = items[index];

        items.erase(items.begin() + index);

        return item;
    }

    void print() const {
        cout << ime << ":";

        for (Item* item : items) {
            cout << " ";
            item->print();
        }

        cout << endl;
    }
};

class Library {
private:
    vector<Item*> items;

public:
    Library() {}

    ~Library() {}

    void add(Item* item) {
        items.push_back(item);
    }

    bool lend(int index, Member& m) {
        if (index < 0 || index >= items.size()) {
            return false;
        }

        m.add(items[index]);

        items.erase(items.begin() + index);

        return true;
    }

    void take_back(Member& m, int index) {
        Item* item = m.remove(index);

        if (item != nullptr) {
            items.push_back(item);
        }
    }

    void print() const {
        cout << "knjiznica:";

        for (Item* item : items) {
            cout << " ";
            item->print();
        }

        cout << endl;
    }
};

int main()
{
    Book dune("Dina", "Frank Herbert");
    Film dune_film("Dina", 155);
    Book odyssey("2001: Odiseja u svemiru", "Arthur C. Clarke");

    Library lib;
    lib.add(&dune);
    lib.add(&dune_film);
    lib.add(&odyssey);
    lib.print();

    Member ana("Ana");
    lib.lend(1, ana);
    std::cout << lib.lend(5, ana) << '\n';
    lib.print();
    ana.print();

    lib.take_back(ana, 0);
    lib.print();
    ana.print();
    return 0;
}

/*
Ocekivani ispis:

    knjiznica: Dina (Frank Herbert) Dina [155 min] 2001: Odiseja u svemiru (Arthur C. Clarke)
    0
    knjiznica: Dina (Frank Herbert) 2001: Odiseja u svemiru (Arthur C. Clarke)
    Ana: Dina [155 min]
    knjiznica: Dina (Frank Herbert) 2001: Odiseja u svemiru (Arthur C. Clarke) Dina [155 min]
    Ana:
*/