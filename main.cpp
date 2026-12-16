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
class Sala {
private:
    vector<Abonament*> lista;

public:
    ~Sala() {
        for (Abonament* a : lista) delete a;
    }

    void citesteFisier(string numeFisier) {
        ifstream f(numeFisier);
        if (!f) {
            cout << "Fisierul " << numeFisier << " lipseste.\n";
            return;
        }
        string tip, nume;
        int id;
        double pret, val;
        while (f >> tip >> id >> nume >> pret >> val) {
            if (tip == "STUDENT") {
                lista.push_back(new AbonamentStudent(id, nume, pret, val));
            } else if (tip == "PREMIUM") {
                lista.push_back(new AbonamentPremium(id, nume, pret, val));
            }
        }
        f.close();
    }

    void salveazaRaport(string numeFisier) {
        ofstream f(numeFisier);
        if (!f) {
            cout << "Eroare la scrierea in " << numeFisier << "\n";
            return;
        }
        double suma = 0;
        for (Abonament* a : lista) {
            a->afisare(f);
            f << "\n";
            suma += a->pretFinal();
        }
        f << "Total incasari: " << suma << "\n";
        f.close();
        cout << "Raport salvat in " << numeFisier << "\n";
    }

    void afisare() {
        if (lista.empty()) {
            cout << "Lista este goala.\n";
            return;
        }
        for (Abonament* a : lista) {
            a->afisare();
            cout << "\n";
        }
    }

    void adauga(Abonament* a) {
        lista.push_back(a);
    }

    Abonament* cauta(int id) {
        for (Abonament* a : lista) {
            if (a->getId() == id) return a;
        }
        return nullptr;
    }

    Abonament* cauta(string nume) {
        for (Abonament* a : lista) {
            if (a->getNume() == nume) return a;
        }
        return nullptr;
    }

    bool sterge(int id) {
        for (size_t i = 0; i < lista.size(); i++) {
            if (lista[i]->getId() == id) {
                delete lista[i];
                lista.erase(lista.begin() + i);
                return true;
            }
        }
        return false;
    }

    void statistici() {
        if (lista.empty()) {
            cout << "Nu exista date.\n";
            return;
        }
        double suma = 0;
        Abonament* maxAb = lista[0];
        for (Abonament* a : lista) {
            suma += a->pretFinal();
            if (a->pretFinal() > maxAb->pretFinal()) maxAb = a;
        }
        cout << "Numar abonamente: " << lista.size() << "\n";
        cout << "Total obiecte create: " << Abonament::getTotalObiecte() << "\n";
        cout << "Suma totala: " << suma << " | Media: " << suma / lista.size() << "\n";
        cout << "Cel mai scump: ";
        maxAb->afisare();
        cout << "\n";
    }
};
