#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <windows.h>

#define N 100 

double* full_elements(double* ptr_array, int n) {
    for (int i = 0; i < n; i++) {
        double x = 1.0 + i * 0.5; 
        ptr_array[i] = x * x - 4.0 * x + 2.0;


    }
    return ptr_array;
}




int put_elements(double* ptr_array, int n) {
    printf("\nЭлементы массива:\n");
    for (int i = 0; i < n; i++) {
        printf("[%d] = %.2lf\n", i, ptr_array[i]);
    }
    return n; 
}


double* calc_elements(double* ptr_array, int n) {
    for (int i = 0; i < n; i++) {
        ptr_array[i] = ptr_array[i] * 2.0;
    }
    return ptr_array;
}

double sum_elements(double* ptr_array, int begin, int end) {
    double sum = 0.0;
    for (int i = begin; i <= end; i++) {
        sum += ptr_array[i];
    }
    return sum;
}

int find_element(double* ptr_array, int n, double element) {
    for (int i = 0; i < n; i++) {

        if (fabs(ptr_array[i] - element) < 1e-4) {
            return i;
        }
    }
    return -1; 
}

int find_min_multiple_pos(double* ptr_array, int n, int k) {
    if (k == 0) {
        return -1; 
    }

    int min_idx = -1; 

    for (int i = 0; i < n; i++) {
        if (fabs(fmod(ptr_array[i], (double)k)) < 1e-6) {


            if (min_idx == -1 || ptr_array[i] < ptr_array[min_idx]) {
                min_idx = i;
            }
        }
    }

    if (min_idx == -1) {
        return -1;
    }


    return min_idx + 1;
}

// ДЗ Вариант 6: порядковый номер минимального элемента > A
int find_min_greater_than_A_pos(double* ptr_array, int n, double A) {
    int min_idx = -1;

    for (int i = 0; i < n; i++) {
        if (ptr_array[i] > A) {
            if (min_idx == -1 || ptr_array[i] < ptr_array[min_idx]) {
                min_idx = i;
            }
        }
    }

    if (min_idx == -1) {
        return -1;
    }
    return min_idx + 1;
}


int main(void) {
    SetConsoleOutputCP(65001);

    double array[N];
    int size;

    printf("Введите размер массива (от 1 до %d) > ", N);
    scanf("%d", &size);

    if (size <= 0 || size > N) {
        printf("Ошибка: некорректный размер массива!\n");
        return 1;
    }


    printf("\nЗАДАНИЕ 1");
    full_elements(array, size);
    put_elements(array, size);
    printf("\nПосле обработки (calc_elements):");
    calc_elements(array, size);
    put_elements(array, size);

  
    printf("\nЗАДАНИЕ 2\n");
    int begin, end;
    printf("Введите начальный индекс begin и конечный end (от 0 до %d): ", size - 1);
    scanf("%d %d", &begin, &end);
    if (begin >= 0 && end < size && begin <= end) {
        double s = sum_elements(array, begin, end);
        printf("Сумма элементов с [%d] по [%d] = %.2lf\n", begin, end, s);
    }
    else {
        printf("Некорректные границы индексов!\n");
    }

    double target;
    printf("\nВведите число для поиска в массиве: ");
    scanf("%lf", &target);
    int found_idx = find_element(array, size, target);
    if (found_idx != -1) {
        printf("Элемент %.2lf найден на позиции с индексом %d\n", target, found_idx);
    }
    else {
        printf("Элемент %.2lf в массиве не найден (-1)\n", target);
    }



    printf("\nЗАДАНИЕ 3 (Вариант 6)\n");
    int k;
    printf("Введите целое число k для проверки кратности: ");
    scanf("%d", &k);

    int pos = find_min_multiple_pos(array, size, k);
    if (pos != -1) {
        printf("Порядковый номер минимального элемента, кратного %d: %d (значение = %.2lf)\n",
            k, pos, array[pos - 1]);
    }
    else {
        printf("В массиве нет элементов, кратных %d (или k = 0).\n", k);
    }


    printf("\nДЗ (Вариант 6)\n");
    double A;
    printf("Введите пороговое значение A: ");
    scanf("%lf", &A);
    int pos_A = find_min_greater_than_A_pos(array, size, A);
    if (pos_A != -1) {
        printf("Порядковый номер минимального элемента, большего %.2lf: %d (значение = %.2lf)\n",
            A, pos_A, array[pos_A - 1]);
    }
    else {
        printf("В массиве нет элементов, больших %.2lf.\n", A);
    }

    return 0;
}
