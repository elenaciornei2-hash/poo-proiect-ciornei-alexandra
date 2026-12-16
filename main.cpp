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
/*  (Atributele clasei de baza):
   Clasa Abonament este clasa de baza. Am pus id, nume si pret la "protected" ca sa fie ascunse
   fata de exterior (incapsulare), dar sa poata fi folosite direct de clasele derivate (Student si
   Premium). Variabila "totalObiecte" este "static", adica apartine clasei in ansamblu si tine
   evidenta cate obiecte Abonament (inclusiv derivate sau copii) s-au creat in total. */


public: // Ce punem aici poate fi apelat din afara clasei (de exemplu din main sau din alte clase)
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

/*
   Aici am cei trei constructori ceruti pentru clasa de baza: constructorul implicit (fara parametri),
   constructorul cu parametri unde folosesc "this->" ca sa diferentiez atributele de parametri si
   validez ca pretul sa fie pozitiv, iar apoi constructorul de copiere. In toti trei cresc contorul
   "totalObiecte" pentru ca de fiecare data se naste un obiect nou. */


    virtual ~Abonament() {
        cout << "Destructor Abonament: " << nume << "\n";
    }

/*  (Destructorul):
   Destructorul afiseaza un mesaj cand se distruge un abonament. L-am facut "virtual" pentru ca in
   clasa Sala tin pointeri de tip Abonament* catre obiecte derivate, iar cand le sterg cu "delete",
   "virtual" asigura ca se apeleaza corect lantul de distrugere fara pierderi de memorie. */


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

/*  (Getteri, setter cu validare si metoda statica):
   Getterii citesc in siguranta id-ul, numele si pretul de baza. Setterul "setPret" protejeaza
   datele: daca primeste un pret <= 0, il respinge si intoarce false, fara sa strice obiectul.
   Functia "getTotalObiecte" este statica si permite aflarea numarului total de obiecte create. */


    virtual double pretFinal() const {
        return pret;
    }

    virtual void afisare(ostream& out = cout) const {
        out << "ID: " << id << " | Nume: " << nume << " | Pret final: " << pretFinal();
    }
};
/*  (Metode virtuale pretFinal si afisare):
   Aceste doua metode sunt "virtual" ca sa poata fi redefinite in clasele derivate si apelate
   polimorfic. Parametrul "ostream& out = cout" este un truc util: implicit afiseaza in consola
   (cout), dar daca ii dau un ofstream (fisier), scrie exact acelasi format direct in fisier. */

int Abonament::totalObiecte = 0;

/*  (Initializarea membrului static):
    o variabila statica declarata in interiorul clasei trebuie definita si initializata o
   singura data in afara ei, altfel linker-ul da eroare la compilare. Aici o pornesc de la 0. */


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
/* (Clasa derivata AbonamentStudent):
   AbonamentStudent mosteneste public clasa Abonament si adauga procentul de reducere. In
   constructori apelez constructorul clasei de baza pentru partea comuna, iar apoi redefinesc
   "pretFinal" (scad procentul din pret) si "afisare" (refolosind Abonament::afisare si adaugand
   reducerea). */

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
/* (Clasa derivata AbonamentPremium):
   AbonamentPremium mosteneste si ea public clasa Abonament, dar in loc de reducere adauga o
   taxa suplimentara "extraSauna". Isi initializeaza partea de baza prin constructorul din Abonament
   si redefineste "pretFinal" (aduna taxa la pret) si "afisare". */

class Sala {
private:
    vector<Abonament*> lista;

public:
    ~Sala() {
        for (Abonament* a : lista) delete a;
    }
/* (Colectia si destructorul clasei Sala):
   Clasa Sala gestioneaza colectia printr-un vector de pointeri Abonament*, ceea ce imi permite sa
   tin in acelasi loc atat abonamente Student, cat si Premium. Fiindca obiectele sunt create cu
   "new", in destructorul ~Sala() fac "delete" pe fiecare ca sa eliberez memoria. */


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
/* (Lucrul cu fisierele date.in si raport.out):
   "citesteFisier" deschide fisierul de intrare, verifica daca exista (ca sa nu crape daca lipseste),
   citeste cate 5 campuri pe rand si instantiaza AbonamentStudent sau AbonamentPremium in functie
   de eticheta. "salveazaRaport" scrie fiecare abonament in fisierul de iesire folosind "afisare(f)",
   calculeaza totalul incasarilor prin "pretFinal()" si il scrie la final. */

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
/* (Afisare, adaugare, cautare supraincarcata si stergere):
   "afisare" parcurge lista si apeleaza polimorfic "a->afisare()". "adauga" insereaza un abonament
   nou in vector. Metoda "cauta" este supraincarcata (acelasi nume, dar parametri diferiti: "int id"
   si "string nume") si intoarce pointerul gasit sau nullptr. "sterge" cauta dupa ID, elibereaza
   obiectul cu "delete" si il elimina din vector cu "erase". */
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
/* (Statistici):
   Functia "statistici" aduna preturile finale ale tuturor abonamentelor active ca sa calculeze
   suma totala si media, afiseaza numarul curent de abonamente si totalul absolut de obiecte create
   (prin metoda statica), si gaseste abonamentul cu cel mai mare pret final. */
int main() {
    Abonament x(99, "TestCopie", 120);
    Abonament y(x);

    Sala sala;
    sala.citesteFisier("date.in");

    int opt = -1;
    while (opt != 0) {
        cout << "\n1. Afisare\n2. Adaugare\n3. Cautare\n4. Modificare pret\n5. Stergere\n6. Statistici\n7. Salvare raport\n0. Iesire\nOptiune: ";
        if (!(cin >> opt)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Optiune invalida.\n";
            continue;
        }
/* (Bucla meniului si validarea optiunii):
   Meniul ruleaza intr-o bucla "while (opt != 0)" pana cand utilizatorul alege 0. Daca la optiune
   se introduc litere in loc de cifra, "!(cin >> opt)" detecteaza eroarea, iar "cin.clear()" si
   "cin.ignore()" curata fluxul ca programul sa nu intre in bucla infinita. */

        if (opt == 1) {
            sala.afisare();
        } else if (opt == 2) {
            int tip, id;
            string nume;
            double pret, val;
            cout << "Tip (1=Student, 2=Premium): "; cin >> tip;
            cout << "ID: "; cin >> id;
            cout << "Nume: "; cin >> nume;
            cout << "Pret baza: "; cin >> pret;
            if (pret <= 0) {
                cout << "Pret invalid.\n";
                continue;
            }
            if (tip == 1) {
                cout << "Reducere (%): "; cin >> val;
                sala.adauga(new AbonamentStudent(id, nume, pret, val));
            } else if (tip == 2) {
                cout << "Extra sauna: "; cin >> val;
                sala.adauga(new AbonamentPremium(id, nume, pret, val));
            } else {
                cout << "Tip invalid.\n";
            }
            /* (Optiunile 1 si 2 - Afisare si Adaugare):
   La optiunea 1 afisez toate abonamentele. La optiunea 2 citesc datele unui abonament nou, verific
   sa nu aiba pret negativ sau zero, iar apoi creez cu "new" un AbonamentStudent sau AbonamentPremium
   si il adaug in "sala". */
            
        } else if (opt == 3) {
            int mod;
            cout << "Cauta dupa (1=ID, 2=Nume): "; cin >> mod;
            Abonament* gasit = nullptr;
            if (mod == 1) {
                int id; cout << "ID: "; cin >> id;
                gasit = sala.cauta(id);
            } else if (mod == 2) {
                string nume; cout << "Nume: "; cin >> nume;
                gasit = sala.cauta(nume);
            }
            if (gasit) { gasit->afisare(); cout << "\n"; }
            else cout << "Nu a fost gasit.\n";
        } else if (opt == 4) {
            int id; double p;
            cout << "ID: "; cin >> id;
            Abonament* a = sala.cauta(id);
            if (!a) { cout << "Nu exista.\n"; continue; }
            cout << "Pret nou: "; cin >> p;
            if (!a->setPret(p)) cout << "Pret invalid.\n";
        } else if (opt == 5) {
            int id;
            cout << "ID de sters: "; cin >> id;
            if (!sala.sterge(id)) cout << "Nu a fost gasit.\n";
            
            /* (Optiunile 3, 4 si 5 - Cautare, Modificare pret si Stergere):
   La optiunea 3 folosesc functia supraincarcata "cauta" fie dupa ID, fie dupa nume, si afisez
   rezultatul sau un mesaj daca nu exista. La optiunea 4 caut abonamentul dupa ID si incerc sa-i
   schimb pretul prin setterul "setPret", care respinge valorile invalide. La optiunea 5 sterg
   abonamentul dupa ID sau anunt daca ID-ul nu a fost gasit. */
            
        } else if (opt == 6) {
            sala.statistici();
        } else if (opt == 7) {
            sala.salveazaRaport("raport.out");
        } else if (opt == 0) {
            cout << "Iesire.\n";
        } else {
            cout << "Optiune inexistenta.\n";
        }
    }
    /* (Optiunile 6, 7, 0 si inchiderea programului):
   Optiunea 6 afiseaza statisticile, optiunea 7 salveaza raportul in "raport.out", iar optiunea 0
   inchide bucla meniului. Daca se scrie un numar in afara intervalului 0..7, apare mesajul de
   optiune inexistenta. La finalul lui "main", obiectele locale se distrug automat si isi
   apeleaza destructorii. */


    return 0; // Spune sistemului de operare ca programul s-a terminat fara erori
} // Inchide functia main
