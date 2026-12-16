#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

class Abonament {
protected:
    int id;
    string nume;
    double pret;
    static int totalObiecte;

public:
    Abonament() {
        id = 0;
        nume = "Anonim";
        pret = 100;
        totalObiecte++;
    }

    Abonament(int id, string nume, double pret) {
        this->id = id;
        this->nume = nume;
        this->pret = (pret > 0) ? pret : 100;
        totalObiecte++;
    }

    Abonament(const Abonament& alt) {
        this->id = alt.id;
        this->nume = alt.nume;
        this->pret = alt.pret;
        totalObiecte++;
    }

    virtual ~Abonament() {
        cout << "Destructor Abonament: " << nume << "\n";
    }

    int getId() const { return id; }
    string getNume() const { return nume; }
    double getPret() const { return pret; }

    bool setPret(double p) {
        if (p <= 0) return false;
        pret = p;
        return true;
    }

    static int getTotalObiecte() {
        return totalObiecte;
    }

    virtual double pretFinal() const {
        return pret;
    }

    virtual void afisare(ostream& out = cout) const {
        out << "ID: " << id << " | Nume: " << nume << " | Pret final: " << pretFinal();
    }
};

int Abonament::totalObiecte = 0;
