#include <cstdio>

int main() {
    int a[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int b[10] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
    int sum_a = 0, sum_b = 0;
    #pragma omp parallel for num_threads(4) reduction(+:sum_a,sum_b)
    for (int i = 0; i < 10; ++i) {
        sum_a += a[i];
        sum_b += b[i];
    }
    double mean_a = sum_a / 10.0, mean_b = sum_b / 10.0;
    std::printf("mean(a)=%.2f, mean(b)=%.2f\n", mean_a, mean_b);
    if (mean_a < mean_b) std::printf("mean(a) < mean(b)\n");
    else if (mean_a > mean_b) std::printf("mean(a) > mean(b)\n");
    else std::printf("mean(a) = mean(b)\n");
}
