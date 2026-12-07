#include <cstdio>
#include <cstdlib>
#include <limits>

int main() {
    const int n = 50;
    int a[n];
    std::srand(42);
    for (int &value : a) {
        value = std::rand() % 201 - 100;
        std::printf("%d ", value);
    }
    int maximum = std::numeric_limits<int>::lowest();
    bool found = false;
    #pragma omp parallel for num_threads(4)
    for (int i = 0; i < n; ++i) {
        if (a[i] % 7 == 0) {
            #pragma omp critical
            {
                if (a[i] > maximum) maximum = a[i];
                found = true;
            }
        }
    }
    if (found) std::printf("\nMaximum divisible by 7: %d\n", maximum);
    else std::printf("\nNo elements divisible by 7\n");
}
