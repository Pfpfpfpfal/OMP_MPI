#include <cstdio>

int main() {
    const int n = 210;
    int square = 0;
    #pragma omp parallel for num_threads(4) reduction(+:square)
    for (int i = 0; i < n; ++i) square += i + i + 1;
    std::printf("210^2 = %d\n", square);
}
