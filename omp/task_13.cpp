#include <cstdio>

int main() {
    int a[30] = {1, 0, 1, 1, 0, 1, 0, 0, 0, 1, 1, 1, 0, 1, 0,
                 1, 0, 0, 0, 1, 0, 1, 1, 1, 0, 0, 0, 1, 0, 1};
    long long result = 0;
    #pragma omp parallel for num_threads(4) reduction(+:result)
    for (int i = 0; i < 30; ++i) {
        // Первый элемент — старший разряд; сдвиг задаёт степень двойки.
        result += static_cast<long long>(a[i]) << (29 - i);
    }
    std::printf("Decimal: %lld\n", result);
}
