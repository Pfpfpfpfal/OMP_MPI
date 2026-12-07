#include <cstdio>
#include <cstdlib>

int main() {
    int a[30];
    std::srand(42);
    for (int &value : a) {
        value = std::rand() % 100;
        std::printf("%d ", value);
    }
    int count = 0;
    #pragma omp parallel for num_threads(4)
    for (int i = 0; i < 30; ++i) {
        if (a[i] % 9 == 0) {
            #pragma omp atomic update
            ++count;
        }
    }
    std::printf("\nDivisible by 9: %d\n", count);
}
