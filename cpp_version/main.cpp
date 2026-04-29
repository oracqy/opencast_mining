#include <ilcplex/ilocplex.h>
#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

// Funkcje pomocnicze do przeliczania współrzędnych (i, j) na unikalny indeks bloku w tablicy
int idx1(int i, int j) { return i * 4 + j; }
int idx2(int i, int j) { return 16 + i * 3 + j; }
int idx3(int i, int j) { return 16 + 9 + i * 2 + j; }
int idx4(int i, int j) { return 16 + 9 + 4 + i * 1 + j; }

int main() {
    IloEnv env;
    try {
        IloModel model(env);

        //  Dane problemu
        vector<double> val1 = {
            1.5,  1.5,  1.5,  0.75,
            1.5,  2.0,  1.5,  0.75,
            1.0,  1.0,  0.75, 0.5,
            0.75, 0.75, 0.5,  0.25
        };
        vector<double> val2 = {
            4.0, 4.0, 2.0,
            3.0, 3.0, 1.0,
            2.0, 2.0, 0.5
        };
        vector<double> val3 = {
            12.0, 6.0,
            5.0,  4.0
        };
        vector<double> val4 = { 6.0 };

        double cost1 = 3000, cost2 = 6000, cost3 = 8000, cost4 = 10000;
        double revenue_per_percent = 2000;

        //  Deklaracja zmiennych

        IloNumVarArray x(env, 30, 0.0, 1.0, ILOFLOAT);
        
        //  Budowa funkcji celu
        IloExpr objective(env);
        for (int i = 0; i < 16; ++i) objective += (val1[i] * revenue_per_percent - cost1) * x[i];
        for (int i = 0; i < 9; ++i)  objective += (val2[i] * revenue_per_percent - cost2) * x[16 + i];
        for (int i = 0; i < 4; ++i)  objective += (val3[i] * revenue_per_percent - cost3) * x[25 + i];
        for (int i = 0; i < 1; ++i)  objective += (val4[i] * revenue_per_percent - cost4) * x[29 + i];

        model.add(IloMaximize(env, objective));
        objective.end();

        //  Budowa ograniczeń
        IloRangeArray constraints(env);

        // Poziom 2 zależy od Poziomu 1
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                int b2 = idx2(i, j);
                constraints.add(x[b2] - x[idx1(i, j)] <= 0);
                constraints.add(x[b2] - x[idx1(i+1, j)] <= 0);
                constraints.add(x[b2] - x[idx1(i, j+1)] <= 0);
                constraints.add(x[b2] - x[idx1(i+1, j+1)] <= 0);
            }
        }

        // Poziom 3 zależy od Poziomu 2
        for (int i = 0; i < 2; ++i) {
            for (int j = 0; j < 2; ++j) {
                int b3 = idx3(i, j);
                constraints.add(x[b3] - x[idx2(i, j)] <= 0);
                constraints.add(x[b3] - x[idx2(i+1, j)] <= 0);
                constraints.add(x[b3] - x[idx2(i, j+1)] <= 0);
                constraints.add(x[b3] - x[idx2(i+1, j+1)] <= 0);
            }
        }

        // Poziom 4 zależy od Poziomu 3
        int b4 = idx4(0, 0);
        constraints.add(x[b4] - x[idx3(0, 0)] <= 0);
        constraints.add(x[b4] - x[idx3(1, 0)] <= 0);
        constraints.add(x[b4] - x[idx3(0, 1)] <= 0);
        constraints.add(x[b4] - x[idx3(1, 1)] <= 0);

        // Dodanie wszystkich ograniczeń geologicznych do modelu
        model.add(constraints);

        //  Rozwiązanie modelu
        IloCplex cplex(model);
        cplex.setOut(env.getNullStream()); // Wyłączenie logów optymalizatora

        if (cplex.solve()) {
            cout << "========================================" << endl;
            cout << "1. OPTYMALNE ROZWIAZANIE" << endl;
            cout << "========================================" << endl;
            cout << "Maksymalny zysk: GBP " << fixed << setprecision(2) << cplex.getObjValue() << endl;
            
            cout << "\nWydobyte bloki:" << endl;
            for (int k = 0; k < 30; ++k) {
                if (cplex.getValue(x[k]) > 0.5) { 
                    cout << "Blok ID " << setw(2) << k << " ";
                    if (k < 16) cout << "(Poziom 1)";
                    else if (k < 25) cout << "(Poziom 2)";
                    else if (k < 29) cout << "(Poziom 3)";
                    else cout << "(Poziom 4)";
                    cout << endl;
                }
            }

            cout << "\n========================================" << endl;
            cout << "2. ANALIZA EKONOMICZNA (Reduced Costs)" << endl;
            cout << "========================================" << endl;
            cout << "Ile musialby wzrosnac zysk z danego bloku, aby oplacalo sie go wykopac?" << endl;
            bool found_rc = false;
            for (int k = 0; k < 30; ++k) {
                // Jeśli bloku nie wykopaliśmy (wartość bliska 0) i jego zredukowany koszt jest istotny
                if (cplex.getValue(x[k]) < 0.5 && cplex.getReducedCost(x[k]) < -0.01) {
                    cout << "Niewydobyty Blok ID " << setw(2) << k << " brakuje mu zysku o: GBP " 
                         << abs(cplex.getReducedCost(x[k])) << endl;
                    found_rc = true;
                }
            }
            if(!found_rc) cout << "Brak." << endl;

            cout << "\n========================================" << endl;
            cout << "3. CENY DUALNE OGRANICZEN (Shadow Prices)" << endl;
            cout << "========================================" << endl;
            cout << "O ile wzroslby nasz zysk, gdybysmy zignorowali wymog wykopania bloku gornego dla bloku dolnego?" << endl;
            
            bool found_dual = false;
            for (int c = 0; c < constraints.getSize(); ++c) {
                double dualValue = cplex.getDual(constraints[c]);
                if (dualValue > 0.01) {
                    cout << "Ograniczenie nr " << setw(2) << c << " (blokujace) -> Cena dualna: GBP " << dualValue << endl;
                    found_dual = true;
                }
            }
            if(!found_dual) cout << "Brak istotnych cen dualnych na ograniczeniach." << endl;

        } else {
            cout << "Nie znaleziono rozwiazania." << endl;
        }

    } catch (IloException& e) {
        cerr << "Blad CPLEX: " << e.getMessage() << endl;
    } catch (...) {
        cerr << "Nieznany blad." << endl;
    }

    env.end();
    return 0;
}