// ЗАДАНИЕ(ЛР №7.1): (ПОРФ) > 14 вариантов
// (И): 10. openmp_itc_10.c
// ...
// double a[N];
// a[0] = 1;
// double x;
// # pragma omp parallel for
// for (i = 1; i < N; i++)
// {
    // x = sqrt(i);
    // a[i] = x * (i + 2 * x + 1);
// }
// ...
#include <iostream>
#include <cmath>
#include <omp.h>
#include <vector>

#define N 1000000

int main() {
    std::vector<double> a(N);
    a[0] = 1.0;

    // Определим число нитей (максимум 4)
    int maxT = omp_get_max_threads();
    int useT = (maxT < 4) ? maxT : 4;
    omp_set_num_threads(useT);

    double t0 = omp_get_wtime();

    // Параллельная часть
#pragma omp parallel for schedule(static)
    for (int i = 1; i < N; ++i) {
        double x = std::sqrt((double)i);  // локальная переменная
        a[i] = x * (i + 2.0 * x + 1.0);
    }

    double t1 = omp_get_wtime();
    std::cout << "Threads: " << useT << "  elapsed: " << (t1 - t0) << " s\n";

    // Проверка корректности
    int errors = 0;
    for (int i = 1; i < N; ++i) {
        double x = std::sqrt((double)i);
        double ref = x * (i + 2.0 * x + 1.0);
        if (std::fabs(a[i] - ref) > 1e-12) {
            errors++;
            if (errors < 10) {
                std::cout << "Mismatch at " << i << ": got " << a[i] << ", ref " << ref << "\n";
            }
        }
    }

    if (errors == 0)
        std::cout << "OK: no mismatches\n";
    else
        std::cout << "Total mismatches: " << errors << "\n";

    return 0;
}