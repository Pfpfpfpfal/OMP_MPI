#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>
#include <omp.h>

struct Point { double x, y, z; };

double distance_squared(const Point &a, const Point &b) {
    double dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
}

double diameter_sequential(const std::vector<Point> &points) {
    double maximum = 0;
    int n = static_cast<int>(points.size());
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            maximum = std::max(maximum, distance_squared(points[i], points[j]));
    return std::sqrt(maximum);
}

double diameter_parallel(const std::vector<Point> &points, int threads) {
    double maximum = 0;
    int n = static_cast<int>(points.size());
    // У первых i больше пар, чем у последних. Короткие порции dynamic
    // распределяют треугольный объём работы и на 2, и на 3, и на 4 нити.
    #pragma omp parallel for num_threads(threads) schedule(dynamic, 1) reduction(max:maximum)
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            maximum = std::max(maximum, distance_squared(points[i], points[j]));
    return std::sqrt(maximum);
}

int main() {
    std::vector<Point> points = {{0, 0, 0}, {3, 0, 0}, {0, 4, 0}, {0, 0, 12}};
    omp_set_dynamic(0);
    double expected = diameter_sequential(points);
    std::printf("Sequential diameter: %.6f\n", expected);
    for (int threads : {2, 4, 3}) {
        double result = diameter_parallel(points, threads);
        std::printf("Threads=%d: diameter=%.6f\n", threads, result);
        if (std::abs(result - expected) > 1e-9) return 1;
    }
}
