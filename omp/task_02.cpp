#include <cstdio>
#include <omp.h>

int main() {
    omp_set_dynamic(0);
    int threads = 3;
    #pragma omp parallel if(threads > 1) num_threads(threads)
    {
        #pragma omp critical
        std::printf("First region: thread %d of %d\n",
                    omp_get_thread_num(), omp_get_num_threads());
    }
    threads = 1;
    #pragma omp parallel if(threads > 1) num_threads(threads)
    {
        std::printf("Second region: thread %d of %d\n",
                    omp_get_thread_num(), omp_get_num_threads());
    }
}
