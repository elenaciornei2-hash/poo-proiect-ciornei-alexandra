# Proiect POO - Sala de sport

## Tema si clase
Gestioneaza abonamentele unei sali de sport:
- `Abonament` (clasa de baza): `id`, `nume`, `pret`, `totalObiecte` (static).
- `AbonamentStudent` (mosteneste public `Abonament`): adauga `reducere` si redefineste `pretFinal()` si `afisare()`.
- `AbonamentPremium` (mosteneste public `Abonament`): adauga `extraSauna` si redefineste `pretFinal()` si `afisare()`.
- `Sala`: contine `vector<Abonament*>` si gestioneaza meniul, fisierele, cautarea supraincarcata si statisticile.

## Compilare si rulare
```bash
g++ main.cpp -o main.exe
./main.exe
```

## Exemplu de rulare
```text
1. Afisare
2. Adaugare
3. Cautare
4. Modificare pret
5. Stergere
6. Statistici
7. Salvare raport
0. Iesire
Optiune: 1
[Student] ID: 1 | Nume: Ana | Pret final: 120 (reducere 20%)
[Premium] ID: 2 | Nume: Mihai | Pret final: 250 (sauna +50)
```
