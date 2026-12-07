#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <omp.h>

bool valid_brackets(const std::string &text, int threads) {
    int n = static_cast<int>(text.size());
    std::vector<int> balance(threads, 0), minimum(threads, 0), valid(threads, 1);
    #pragma omp parallel for num_threads(threads)
    for (int block = 0; block < threads; ++block) {
        for (int i = n * block / threads; i < n * (block + 1) / threads; ++i) {
            if (text[i] == '(') ++balance[block];
            else if (text[i] == ')') --balance[block];
            else if (text[i] != ',') valid[block] = 0;
            minimum[block] = std::min(minimum[block], balance[block]);
        }
    }
    std::vector<int> start_balance(threads);
    int total = 0;
    for (int block = 0; block < threads; ++block) {
        if (!valid[block] || total + minimum[block] < 0) return false;
        start_balance[block] = total;
        total += balance[block];
    }
    if (total != 0) return false;

    #pragma omp parallel for num_threads(threads) schedule(dynamic, 1)
    for (int block = 0; block < threads; ++block) {
        int depth = start_balance[block];
        for (int i = n * block / threads; i < n * (block + 1) / threads; ++i) {
            if (text[i] == ',' && depth == 0) valid[block] = 0;
            if (text[i] == ')') --depth;
            if (text[i] != '(') continue;
            ++depth;
            // Проверяем только запятые на внешнем уровне этой пары.
            int local_depth = 1, commas = 0;
            for (int j = i + 1; j < n; ++j) {
                if (text[j] == '(') ++local_depth;
                else if (text[j] == ')') --local_depth;
                else if (text[j] == ',' && local_depth == 1) ++commas;
                if (local_depth == 0) break;
            }
            if (commas != 1) valid[block] = 0;
        }
    }
    for (int value : valid) if (!value) return false;
    return true;
}

int main() {
    std::string text;
    std::cout << "Enter parentheses with commas: ";
    std::getline(std::cin, text);
    omp_set_dynamic(0);
    for (int threads : {2, 3})
        std::cout << threads << " threads: "
                  << (valid_brackets(text, threads) ? "valid" : "invalid") << '\n';
}
