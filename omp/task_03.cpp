#include <cstdio>
#include <omp.h>

int main() {
    omp_set_dynamic(0);
    int a = 10, b = 20;
    std::printf("Before first region: a=%d, b=%d\n", a, b);
    #pragma omp parallel num_threads(2) private(a) firstprivate(b)
    {
        int id = omp_get_thread_num();
        a = 10; // private не копирует исходное значение: задаём его явно.
        a += id;
        b += id;
        #pragma omp critical
        std::printf("Thread %d: a=%d, b=%d\n", id, a, b);
    }
    std::printf("After first region: a=%d, b=%d\n", a, b);

    std::printf("Before second region: a=%d, b=%d\n", a, b);
    #pragma omp parallel num_threads(4) shared(a) private(b)
    {
        int id = omp_get_thread_num();
        b = 20; // У каждой нити своя переменная b.
        b -= id;
        #pragma omp critical
        {
            a -= id; // Защищаем и изменение, и чтение общей переменной.
            std::printf("Thread %d: a=%d, b=%d\n", id, a, b);
        }
    }
    std::printf("After second region: a=%d, b=%d\n", a, b);
}
