#include <iostream>
#include <string>
#include <vector>
#include <omp.h>

bool opening(char c) { return c == '(' || c == '[' || c == '{'; }
bool closing(char c) { return c == ')' || c == ']' || c == '}'; }
bool pair(char a, char b) {
    return (a == '(' && b == ')') || (a == '[' && b == ']') || (a == '{' && b == '}');
}

bool valid_brackets(const std::string &text, int threads) {
    std::vector<std::string> remaining(threads);
    std::vector<int> valid(threads, 1);
    int n = static_cast<int>(text.size());
    #pragma omp parallel for num_threads(threads)
    for (int block = 0; block < threads; ++block) {
        std::string stack;
        int begin = n * block / threads, end = n * (block + 1) / threads;
        for (int i = begin; i < end; ++i) {
            char c = text[i];
            if (opening(c)) stack += c;
            else if (closing(c)) {
                if (!stack.empty() && opening(stack.back())) {
                    if (!pair(stack.back(), c)) valid[block] = 0;
                    stack.pop_back();
                } else stack += c; // Может найти пару в предыдущем блоке.
            } else valid[block] = 0;
        }
        remaining[block] = stack;
    }
    // Склеиваем остатки строго в исходном порядке блоков.
    std::string stack;
    for (int block = 0; block < threads; ++block) {
        if (!valid[block]) return false;
        for (char c : remaining[block]) {
            if (opening(c)) stack += c;
            else {
                if (stack.empty() || !pair(stack.back(), c)) return false;
                stack.pop_back();
            }
        }
    }
    return stack.empty();
}

int main() {
    std::string text;
    std::cout << "Enter brackets: ";
    std::getline(std::cin, text);
    omp_set_dynamic(0);
    for (int threads : {2, 3})
        std::cout << threads << " threads: "
                  << (valid_brackets(text, threads) ? "valid" : "invalid") << '\n';
}
