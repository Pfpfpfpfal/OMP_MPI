#include <cstdio>
#include <vector>
#include <omp.h>

int main() {
    const int n = 2000;
    std::vector<double> matrix(n * n), x(n), sequential(n), parallel(n);
    for (int i = 0; i < n; ++i) {
        x[i] = i % 7;
        for (int j = 0; j < n; ++j) matrix[i * n + j] = (i + j) % 10;
    }
    double start = omp_get_wtime();
    for (int i = 0; i < n; ++i) {
        double sum = 0;
        for (int j = 0; j < n; ++j) sum += matrix[i * n + j] * x[j];
        sequential[i] = sum;
    }
    double sequential_time = omp_get_wtime() - start;
    std::printf("Sequential: %.6f s\n", sequential_time);
    omp_set_dynamic(0);
    for (int threads : {2, 3, 4}) {
        start = omp_get_wtime();
        #pragma omp parallel for num_threads(threads) schedule(static)
        for (int i = 0; i < n; ++i) {
            double sum = 0;
            for (int j = 0; j < n; ++j) sum += matrix[i * n + j] * x[j];
            parallel[i] = sum;
        }
        double parallel_time = omp_get_wtime() - start;
        bool equal = sequential == parallel; // Все суммы здесь точно представимы в double.
        std::printf("Threads=%d: %.6f s, speedup=%.2f, equal=%s\n",
                    threads, parallel_time, sequential_time / parallel_time, equal ? "yes" : "no");
        if (!equal) return 1;
    }
}
