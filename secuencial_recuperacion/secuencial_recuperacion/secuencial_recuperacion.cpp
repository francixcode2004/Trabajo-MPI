#include <iostream>
#include <chrono>
#include <cstdlib>
int main() {
    const int N = 1024;
    double** A = new double* [N];
    double** B = new double* [N];
    double** C = new double* [N];
    for (int i = 0; i < N; i++) {
        A[i] = new double[N];
        B[i] = new double[N];
        C[i] = new double[N];
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            A[i][j] = rand() % 100;
            B[i][j] = rand() % 100;
            C[i][j] = 0.0;
        }
    }
    auto t0 = std::chrono::high_resolution_clock::now();
    // Multiplicación secuencial
    for (int i = 0; i < N; i++) {
        for (int k = 0; k < N; k++) {
            double tmp = A[i][k];
            for (int j = 0; j < N; j++) {
                C[i][j] += tmp * B[k][j];
            }
        }
    }
    auto t1 = std::chrono::high_resolution_clock::now();
    double T1 = std::chrono::duration<double>(t1 - t0).count();
    std::cout << "Tiempo secuencial (T1): " << T1 << " segundos\n";
    for (int i = 0; i < N; i++) {
        delete[] A[i];
        delete[] B[i];
        delete[] C[i];
    }
    delete[] A;
    delete[] B;
    delete[] C;
    return 0;
}
