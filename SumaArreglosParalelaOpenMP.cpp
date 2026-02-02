// SumaArreglosParalelaOpenMP.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>
#include <random>
#include <iomanip>

#ifdef _OPENMP
#include <omp.h>
#endif

using namespace std;

int main() {
    // Para que sea rápido y demostrativo
    const int N = 2000;

    vector<int> A(N), B(N), R(N);

    // 1) Llenado aleatorio
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(1, 100);

    for (int i = 0; i < N; i++) {
        A[i] = dist(gen);
        B[i] = dist(gen);
    }

    // 2) Fijar número de hilos
#ifdef _OPENMP
    omp_set_num_threads(2);
#endif

    // 3) Suma paralela
    // schedule(static) tiende a repartir por bloques (chunking)
#pragma omp parallel for schedule(static)
    for (int i = 0; i < N; i++) {
#ifdef _OPENMP
        int tid = omp_get_thread_num();
#else
        int tid = 0;
#endif

        R[i] = A[i] + B[i];

        // Solo imprimimos algunas posiciones para evidenciar el hilo.
        if (i < 10 || i >= N - 10) {
#pragma omp critical
            {
                cout << "Hilo " << tid << " calculo R[" << i << "] = "
                    << A[i] << " + " << B[i] << " = " << R[i] << "\n";
            }
        }
    }

    // 4) Imprimir parte de los arreglos para comprobar
    cout << "\n--- Muestra de arreglos (primeros 15) ---\n";
    cout << left << setw(8) << "i"
        << setw(8) << "A[i]"
        << setw(8) << "B[i]"
        << setw(8) << "R[i]" << "\n";
    cout << "----------------------------------------\n";

    int show = min(N, 15);
    for (int i = 0; i < show; i++) {
        cout << left << setw(8) << i
            << setw(8) << A[i]
            << setw(8) << B[i]
            << setw(8) << R[i] << "\n";
    }

    // 5) Validación automática para demostrar corrección
    bool ok = true;
    for (int i = 0; i < N; i++) {
        if (R[i] != A[i] + B[i]) {
            ok = false;
            cout << "\nERROR: en i=" << i << " no coincide R[i] = A[i] + B[i]\n";
            break;
        }
    }

    cout << "\nVerificacion final: " << (ok ? "OK (R = A + B)" : "FALLA") << "\n";

#ifdef _OPENMP
    cout << "OpenMP activo. Hilos configurados: 2\n";
#else
    cout << "OpenMP NO activo (compilado sin /openmp).\n";
#endif

    return 0;
}



// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
