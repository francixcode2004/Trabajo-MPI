#include <mpi.h>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>
const int N = 1024;
int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    if (N % size != 0) {
        if (rank == 0) {
            std::cerr << "Error: N debe ser divisible por el número de procesos." << std::endl;
        }
        MPI_Finalize();
        return 1;
    }
    int rows_per_process = N / size;
    // Buffers
    std::vector<double> A;
    std::vector<double> B(N * N);
    std::vector<double> C;
    std::vector<double> local_A(rows_per_process * N);
    std::vector<double> local_C(rows_per_process * N);
    double T1 = 0.0;
    double Tp = 0.0;
    if (rank == 0) {
        A.resize(N * N);
        C.resize(N * N);
        for (int i = 0; i < N * N; ++i) {
            A[i] = static_cast<double>(std::rand()) / RAND_MAX * 10.0;
            B[i] = static_cast<double>(std::rand()) / RAND_MAX * 10.0;
        }
        std::cout << "Numero de procesos: " << size << "\n";
        std::cout << "Tamaño de matrices A, B, C: " << N << " x " << N << "\n\n";
        // TIEMPO SECUENCIAL
        std::vector<double> C_seq(N * N);
        double start_seq = MPI_Wtime();
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                double sum = 0.0;
                for (int k = 0; k < N; ++k) {
                    sum += A[i * N + k] * B[k * N + j];
                }
                C_seq[i * N + j] = sum;
            }
        }
        double end_seq = MPI_Wtime();
        T1 = end_seq - start_seq;
        std::cout << "Tiempo SECUENCIAL (T1): " << T1 << " segundos\n\n";
    }
    // Broadcast de T1
    MPI_Bcast(&T1, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    double start_par = MPI_Wtime();
    MPI_Bcast(B.data(), N * N, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    MPI_Scatter(
        A.data(), rows_per_process * N, MPI_DOUBLE,
        local_A.data(), rows_per_process * N, MPI_DOUBLE,
        0, MPI_COMM_WORLD
    );
    // Cálculo paralelo
    for (int i = 0; i < rows_per_process; ++i) {
        for (int j = 0; j < N; ++j) {
            double sum = 0.0;
            for (int k = 0; k < N; ++k) {
                sum += local_A[i * N + k] * B[k * N + j];
            }
            local_C[i * N + j] = sum;
        }
    }
    MPI_Gather(
        local_C.data(), rows_per_process * N, MPI_DOUBLE,
        C.data(), rows_per_process * N, MPI_DOUBLE,
        0, MPI_COMM_WORLD
    );
    double end_par = MPI_Wtime();
    Tp = end_par - start_par;
    if (rank == 0) {
        double speedup = T1 / Tp;
        double efficiency = speedup / size;
        std::cout << "Tiempo paralelo (Tp): " << Tp << " segundos\n";
        std::cout << "Speedup = " << speedup << "\n";
        std::cout << "Eficiencia = " << efficiency << "\n\n";
        std::cout << "Primera fila de matriz C:\n";
        for (int j = 0; j < N; ++j) {
            std::cout << std::fixed << std::setprecision(2) << C[j] << " ";
        }
        std::cout << "\n";
    }
    MPI_Finalize();
    return 0;
}