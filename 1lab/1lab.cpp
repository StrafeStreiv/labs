// ЗАДАНИЕ(ЛР №6):
// (П)17. Дана последовательность натуральных чисел {a0…an–1}. Создать
// OpenMP - приложение для вычисления общей суммы и всех промежуточных сумм.

#include <iostream>
#include <omp.h>
#include <vector>
#include <locale>

#define N 10

int main() {
    std::vector<int> A = { 1,2,3,4,5,6,7,8,9,10 };
    std::vector<int> prefix(N);
    int total = 0;

    // Считаем общую сумму параллельно
#pragma omp parallel for reduction(+:total)
    for (int i = 0; i < N; i++) {
        total += A[i];
    }

    int num_threads = 0;
#pragma omp parallel
    {
#pragma omp single
        num_threads = omp_get_num_threads();

        int tid = omp_get_thread_num();
        int chunk = N / num_threads;
        int start = tid * chunk;
        int end = (tid == num_threads - 1) ? N : start + chunk;

        // Локальные суммы внутри блока
        prefix[start] = A[start];
        for (int i = start + 1; i < end; i++) {
            prefix[i] = prefix[i - 1] + A[i];
        }

#pragma omp barrier

        // Прибавляем сдвиг от предыдущих блоков
        int shift = 0;
        for (int j = 0; j < tid; j++) {
            shift += prefix[(j + 1) * chunk - 1];
        }
        if (tid > 0) {
            for (int i = start; i < end; i++) {
                prefix[i] += shift;
            }
        }
    }

    std::setlocale(LC_ALL, "Russian");
    std::cout << "Промежуточные суммы:\n";
    for (int i = 0; i < N; i++) {
        std::cout << prefix[i] << " ";
    }
    std::cout << "\nОбщая сумма: " << total << "\n";

    return 0;
}