#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    // Задание 3: Средняя арифметическая матрицы N*M

    const int N = 3;  // количество строк
    const int M = 4;  // количество столбцов

    int matrix[N][M] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12}
    };

    cout << "Задание 3: Средняя арифметическая матрицы " << N << "*" << M << endl;
    cout << "Матрица:" << endl;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }

    // Решение на C++
    int sum_cpp = 0;
    int total_elements = N * M;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            sum_cpp += matrix[i][j];
        }
    }

    float average_cpp = (float)sum_cpp / total_elements;
    cout << "Сумма элементов (C++): " << sum_cpp << endl;
    cout << "Средняя арифметическая (C++): " << average_cpp << endl;

    // Решение на ассемблере
    int sum_asm = 0;
    float average_asm = 0;

    __asm {
        mov sum_asm, 0          // обнуляем сумму
        mov ecx, N              // количество строк

        lea esi, matrix         // адрес матрицы

        row_loop :
        push ecx                // сохраняем счетчик строк
            mov ecx, M              // количество столбцов

            col_loop :
        mov eax, [esi]          // загружаем элемент матрицы
            add sum_asm, eax        // добавляем к сумме

            add esi, 4              // следующий элемент (int = 4 байта)
            loop col_loop           // цикл по столбцам

            pop ecx                 // восстанавливаем счетчик строк
            loop row_loop           // цикл по строкам

            // Вычисляем среднее арифметическое
            mov eax, sum_asm        // загружаем сумму
            mov ebx, N              // загружаем N
            imul ebx, M             // ebx = N * M (общее количество элементов)

            // Преобразуем в float для точного деления
            mov total_elements, ebx // сохраняем общее количество
    }

    // Вычисляем среднее после ассемблера
    average_asm = (float)sum_asm / total_elements;

    cout << "Сумма элементов (Ассемблер): " << sum_asm << endl;
    cout << "Средняя арифметическая (Ассемблер): " << average_asm << endl;

    return 0;
}