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

class AbonamentStudent : public Abonament {
private:
    double reducere;

public:
    AbonamentStudent() : Abonament(), reducere(20) {}

    AbonamentStudent(int id, string nume, double pret, double reducere)
        : Abonament(id, nume, pret) {
        this->reducere = (reducere >= 0 && reducere < 100) ? reducere : 20;
    }

    double pretFinal() const override {
        return pret * (1.0 - reducere / 100.0);
    }

    void afisare(ostream& out = cout) const override {
        out << "[Student] ";
        Abonament::afisare(out);
        out << " (reducere " << reducere << "%)";
    }
};

class AbonamentPremium : public Abonament {
private:
    double extraSauna;

public:
    AbonamentPremium() : Abonament(), extraSauna(50) {}

    AbonamentPremium(int id, string nume, double pret, double extraSauna)
        : Abonament(id, nume, pret) {
        this->extraSauna = (extraSauna >= 0) ? extraSauna : 50;
    }

    double pretFinal() const override {
        return pret + extraSauna;
    }

    void afisare(ostream& out = cout) const override {
        out << "[Premium] ";
        Abonament::afisare(out);
        out << " (sauna +" << extraSauna << ")";
    }
};
