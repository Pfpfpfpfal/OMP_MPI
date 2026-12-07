#include <cstdio>
#include <cstdlib>

int main() {
    int d[6][8];
    std::srand(42);
    for (int i = 0; i < 6; ++i) {
        for (int j = 0; j < 8; ++j) {
            d[i][j] = std::rand() % 100;
            std::printf("%3d", d[i][j]);
        }
        std::printf("\n");
    }
    int minimum = d[0][0], maximum = d[0][0];
    #pragma omp parallel for num_threads(4)
    for (int i = 0; i < 6; ++i) {
        for (int j = 0; j < 8; ++j) {
            #pragma omp critical
            {
                if (d[i][j] < minimum) minimum = d[i][j];
                if (d[i][j] > maximum) maximum = d[i][j];
            }
        }
    }
    std::printf("min=%d, max=%d\n", minimum, maximum);
}
