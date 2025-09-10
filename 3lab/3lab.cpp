// ЛР №7.2 (вариант 17)
// Определить множество индексов i, для которых A[i] и B[i] 
// не имеют общих делителей (единицу не учитывать).

#include <iostream>
#include <vector>
#include <omp.h>

#define N 20000   

// Функция для нахождения НОД (алгоритм Евклида)
int gcd(int a, int b) {
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int main() {
    std::vector<int> A(N), B(N);

    // Пример заполнения массивов
    for (int i = 0; i < N; i++) {
        A[i] = (i + 2) * 3;   // любые положительные числа
        B[i] = (i + 5) * 2;
    }

    std::vector<int> indices;   // общий результат

    double t0 = omp_get_wtime();

    // Параллельный поиск индексов
#pragma omp parallel
    {
        std::vector<int> local;   // локальный буфер для каждого потока

#pragma omp for nowait
        for (int i = 0; i < N; i++) {
            int g = gcd(A[i], B[i]);  // наибольший общий делитель
            if (g == 1) {
                local.push_back(i);
            }
        }

        // Слияние локальных результатов в общий массив
#pragma omp critical
        indices.insert(indices.end(), local.begin(), local.end());
    }

    double t1 = omp_get_wtime();
    std::setlocale(LC_ALL, "Russian");
    std::cout << "Найдено индексов: " << indices.size() << "\n";
    std::cout << "Первые 20 индексов: ";
    for (size_t i = 0; i < indices.size() && i < 20; i++) {
        std::cout << indices[i] << " ";
    }
    std::cout << "\n";
    std::cout << "Время выполнения: " << (t1 - t0) << " сек\n";

    return 0;
}
