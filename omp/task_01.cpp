#include <cstdio>
#include <omp.h>

int main() {
    omp_set_dynamic(0);
    #pragma omp parallel num_threads(8)
    {
        #pragma omp critical
        std::printf("Thread %d of %d: Hello World\n",
                    omp_get_thread_num(), omp_get_num_threads());
    }
}
