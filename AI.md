# AI.md

## 5 prompturi principale
1. "Scrie clasa de baza Abonament in C++ cu constructori, this->, constructor de copiere si membru static." -> Am folosit structura clasei si contorul static.
2. "Adauga clasele derivate AbonamentStudent si AbonamentPremium care redefinesc pretul final." -> Am folosit mostenirea publica si metodele redefinite.
3. "Scrie clasa Sala cu vector de pointeri si metoda cauta supraincarcata dupa id si nume." -> Am folosit cele doua functii `cauta` si vectorul de `Abonament*`.
4. "Adauga citirea din date.in, salvarea in raport.out si meniul cu 7 optiuni." -> Am folosit fluxurile `ifstream`/`ofstream` si bucla meniului.
5. "Scrie README.md si .gitignore pentru fisierele .exe si .o." -> Am preluat comenzile de compilare si regulile de ignorare.

## Greseala corectata
AI-ul a pus destructorul `~Abonament()` fara `virtual`, ceea ce la stergerea prin `Abonament*` ar fi apelat doar destructorul clasei de baza. Am adaugat `virtual ~Abonament()`.

## Ce am invatat
Am invatat sa verific codul generat de AI...” – AI-ul scrie repede părți repetitive (meniu, citire din fișiere, schelet de clase), dar mai greșește detalii fine sau face presupuneri care nu se potrivesc cerințelor tale, așa că trebuie să citești și să controlezi tu ce a scris.
