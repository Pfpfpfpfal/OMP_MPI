#include <cstdio>
#include <omp.h>

int main() {
    int a[10] = {4, 8, -3, 5, 1, 7, 2, 9, 0, 6};
    int b[10] = {2, 5, 11, 3, 8, 0, -4, 6, 9, 1};
    omp_set_dynamic(0);
    #pragma omp parallel num_threads(2)
    {
        int id = omp_get_thread_num();
        if (id == 0) {
            int minimum = a[0];
            for (int i = 1; i < 10; ++i)
                if (a[i] < minimum) minimum = a[i];
            #pragma omp critical
            std::printf("Thread 0: min(a)=%d\n", minimum);
        } else if (id == 1) {
            int maximum = b[0];
            for (int i = 1; i < 10; ++i)
                if (b[i] > maximum) maximum = b[i];
            #pragma omp critical
            std::printf("Thread 1: max(b)=%d\n", maximum);
        }
    }
}
