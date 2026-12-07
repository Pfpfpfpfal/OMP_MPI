#include <cstdio>
#include <cstdlib>
#include <omp.h>

int main() {
    int d[6][8];
    std::srand(42); // Фиксированное зерно удобно для повторной проверки.
    for (int i = 0; i < 6; ++i) {
        for (int j = 0; j < 8; ++j) {
            d[i][j] = std::rand() % 100;
            std::printf("%3d", d[i][j]);
        }
        std::printf("\n");
    }
    #pragma omp parallel sections num_threads(3)
    {
        #pragma omp section
        {
            int sum = 0;
            for (int i = 0; i < 6; ++i)
                for (int j = 0; j < 8; ++j) sum += d[i][j];
            #pragma omp critical
            std::printf("Thread %d: mean=%.3f\n", omp_get_thread_num(), sum / 48.0);
        }
        #pragma omp section
        {
            int minimum = d[0][0], maximum = d[0][0];
            for (int i = 0; i < 6; ++i)
                for (int j = 0; j < 8; ++j) {
                    if (d[i][j] < minimum) minimum = d[i][j];
                    if (d[i][j] > maximum) maximum = d[i][j];
                }
            #pragma omp critical
            std::printf("Thread %d: min=%d, max=%d\n", omp_get_thread_num(), minimum, maximum);
        }
        #pragma omp section
        {
            int count = 0;
            for (int i = 0; i < 6; ++i)
                for (int j = 0; j < 8; ++j)
                    if (d[i][j] % 3 == 0) ++count;
            #pragma omp critical
            std::printf("Thread %d: divisible by 3: %d\n", omp_get_thread_num(), count);
        }
    }
}
