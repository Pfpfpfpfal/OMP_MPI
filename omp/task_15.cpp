#include <cstdio>
#include <vector>

bool is_prime(int number) {
    if (number < 2) return false;
    for (int divisor = 2; divisor <= number / divisor; ++divisor)
        if (number % divisor == 0) return false;
    return true;
}

int main() {
    const int left = 1, right = 100;
    // vector<bool> не подходит: разные флаги могут занимать одно машинное слово.
    std::vector<int> prime(right - left + 1);
    #pragma omp parallel for num_threads(4) schedule(dynamic, 4)
    for (int number = left; number <= right; ++number)
        prime[number - left] = is_prime(number);
    for (int number = left; number <= right; ++number)
        if (prime[number - left]) std::printf("%d ", number);
    std::printf("\n");
}
