#include <cstdio>
#include <omp.h>

void print_thread(int id, int count) {
    std::printf("Thread %d of %d: Hello World\n", id, count);
}

int main() {
    omp_set_dynamic(0);
    std::puts("1. Barrier after each turn");
    #pragma omp parallel num_threads(8)
    {
        for (int turn = omp_get_num_threads() - 1; turn >= 0; --turn) {
            if (omp_get_thread_num() == turn)
                print_thread(turn, omp_get_num_threads());
            #pragma omp barrier
        }
    }

    std::puts("2. Critical section and turn counter");
    int turn = 0;
    #pragma omp parallel num_threads(8) shared(turn)
    {
        int id = omp_get_thread_num();
        #pragma omp single
        turn = omp_get_num_threads() - 1;
        bool printed = false;
        while (!printed) {
            #pragma omp critical
            {
                if (turn == id) {
                    print_thread(id, omp_get_num_threads());
                    --turn;
                    printed = true;
                }
            }
        }
    }

    std::puts("3. Collect identifiers, then print in a single thread");
    int ids[8], count = 0;
    #pragma omp parallel num_threads(8)
    {
        ids[omp_get_thread_num()] = omp_get_thread_num();
        #pragma omp single
        count = omp_get_num_threads();
    }
    for (int i = count - 1; i >= 0; --i) print_thread(ids[i], count);

    std::puts("4. Atomic turn counter");
    #pragma omp parallel num_threads(8) shared(turn)
    {
        int id = omp_get_thread_num();
        #pragma omp single
        turn = omp_get_num_threads() - 1;
        int current;
        do {
            #pragma omp atomic read
            current = turn;
        } while (current != id);
        print_thread(id, omp_get_num_threads());
        #pragma omp atomic update
        --turn;
    }

    std::puts("5. Lock and turn counter");
    omp_lock_t lock;
    omp_init_lock(&lock);
    #pragma omp parallel num_threads(8) shared(turn, lock)
    {
        int id = omp_get_thread_num();
        #pragma omp single
        turn = omp_get_num_threads() - 1;
        bool printed = false;
        while (!printed) {
            omp_set_lock(&lock);
            if (turn == id) {
                print_thread(id, omp_get_num_threads());
                --turn;
                printed = true;
            }
            omp_unset_lock(&lock);
        }
    }
    omp_destroy_lock(&lock);
}
