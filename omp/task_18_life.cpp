#include <cstdio>
#include <omp.h>

const int rows = 5, columns = 5;

int next_cell(const int (&field)[rows][columns], int i, int j) {
    int neighbors = 0;
    for (int di = -1; di <= 1; ++di)
        for (int dj = -1; dj <= 1; ++dj) {
            int ni = i + di, nj = j + dj;
            if ((di != 0 || dj != 0) && ni >= 0 && ni < rows && nj >= 0 && nj < columns)
                neighbors += field[ni][nj];
        }
    return neighbors == 3 || (field[i][j] == 1 && neighbors == 2);
}

void step_sequential(const int (&field)[rows][columns], int (&next)[rows][columns]) {
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j) next[i][j] = next_cell(field, i, j);
}

void step_parallel(const int (&field)[rows][columns], int (&next)[rows][columns]) {
    #pragma omp parallel for num_threads(4)
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j) next[i][j] = next_cell(field, i, j);
}

void step_simd(const int (&field)[rows][columns], int (&next)[rows][columns]) {
    // SIMD: одна инструкция обрабатывает несколько элементов внутри ядра.
    // Мёртвая рамка убирает проверки границ из основного цикла.
    int padded[rows + 2][columns + 2] = {};
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j) padded[i + 1][j + 1] = field[i][j];
    for (int i = 0; i < rows; ++i) {
        #pragma omp simd
        for (int j = 0; j < columns; ++j) {
            int neighbors = padded[i][j] + padded[i][j + 1] + padded[i][j + 2]
                          + padded[i + 1][j] + padded[i + 1][j + 2]
                          + padded[i + 2][j] + padded[i + 2][j + 1] + padded[i + 2][j + 2];
            next[i][j] = neighbors == 3 || (field[i][j] == 1 && neighbors == 2);
        }
    }
}

void print(const int (&field)[rows][columns]) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) std::printf("%c ", field[i][j] ? '#' : '.');
        std::printf("\n");
    }
}

int main() {
    int field[rows][columns] = {};
    field[2][1] = field[2][2] = field[2][3] = 1; // Осциллятор «мигалка».
    int sequential[rows][columns], parallel[rows][columns], simd[rows][columns];
    step_sequential(field, sequential);
    step_parallel(field, parallel);
    step_simd(field, simd);
    std::puts("Initial:");
    print(field);
    std::puts("Next:");
    print(parallel);
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (sequential[i][j] != parallel[i][j] || sequential[i][j] != simd[i][j]) return 1;
    std::puts("Sequential, OpenMP and SIMD results match.");
}
