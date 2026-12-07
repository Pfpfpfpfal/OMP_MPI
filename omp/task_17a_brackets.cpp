#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <omp.h>

bool valid_brackets(const std::string &text, int threads) {
    std::vector<int> balance(threads, 0), minimum(threads, 0), valid(threads, 1);
    int n = static_cast<int>(text.size());
    #pragma omp parallel for num_threads(threads)
    for (int block = 0; block < threads; ++block) {
        int begin = n * block / threads, end = n * (block + 1) / threads;
        for (int i = begin; i < end; ++i) {
            if (text[i] == '(') ++balance[block];
            else if (text[i] == ')') --balance[block];
            else valid[block] = 0;
            minimum[block] = std::min(minimum[block], balance[block]);
        }
    }
    int total = 0;
    for (int block = 0; block < threads; ++block) {
        if (!valid[block] || total + minimum[block] < 0) return false;
        total += balance[block];
    }
    return total == 0;
}

int main() {
    std::string text;
    std::cout << "Enter parentheses: ";
    std::getline(std::cin, text);
    omp_set_dynamic(0);
    for (int threads : {2, 3})
        std::cout << threads << " threads: "
                  << (valid_brackets(text, threads) ? "valid" : "invalid") << '\n';
}
