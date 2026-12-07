#include <cstdio>
#include <omp.h>

int main() {
    int a[12], b[12], c[12];
    omp_set_dynamic(0);
    omp_set_num_threads(3);
    #pragma omp parallel
    {
        #pragma omp for schedule(static, 2)
        for (int i = 0; i < 12; ++i) {
            a[i] = i;
            b[i] = 2 * i;
            #pragma omp critical
            std::printf("First: thread %d/%d, i=%d, a=%d, b=%d\n",
                        omp_get_thread_num(), omp_get_num_threads(), i, a[i], b[i]);
        }
    }
    omp_set_num_threads(4);
    #pragma omp parallel
    {
        #pragma omp for schedule(dynamic, 2)
        for (int i = 0; i < 12; ++i) {
            c[i] = a[i] + b[i];
            #pragma omp critical
            std::printf("Second: thread %d/%d, i=%d, c=%d\n",
                        omp_get_thread_num(), omp_get_num_threads(), i, c[i]);
        }
    }
}
