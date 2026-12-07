
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

// Функция заполнения массива
double* full_elements(double* ptr_array, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("Введите элемент [%d]: ", i + 1);
        scanf("%lf", &ptr_array[i]);
    }

    return ptr_array;
}

// Функция вычисления среднего арифметического
double* calc_elements(double* ptr_array, int size)
{
    double* new_array;
    double sum = 0;
    int count = 0;

    new_array = (double*)malloc(sizeof(double));

    if (new_array == NULL)
    {
        puts("Ошибка выделения памяти!");
        return NULL;
    }

    for (int i = 0; i < size; i++)
    {
        if (ptr_array[i] != 0)
        {
            sum += ptr_array[i];
            count++;
        }
    }

    if (count > 0)
        new_array[0] = sum / count;
    else
        new_array[0] = 0;

    return new_array;
}

// Функция вывода массива
int put_elements(double* ptr_array, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("%.2lf ", ptr_array[i]);
    }

    printf("\n");

    return 0;
}

int main()
{
    setlocale(LC_ALL, "RUS");

    int size;
    double* ptr_array;
    double* new_array;

    // Ввод размера массива
    printf("Введите размер массива: ");
    scanf("%d", &size);

    if (size <= 0)
    {
        printf("Ошибка! Размер массива должен быть больше нуля.\n");
        return -1;
    }

    // Выделение памяти для исходного массива
    ptr_array = (double*)malloc(size * sizeof(double));

    if (ptr_array == NULL)
    {
        puts("Ошибка выделения памяти!");
        return -1;
    }

    // Заполнение массива
    printf("\nЗаполнение исходного массива:\n");
    full_elements(ptr_array, size);

    // Вычисление среднего арифметического
    new_array = calc_elements(ptr_array, size);

    if (new_array == NULL)
    {
        free(ptr_array);
        return -1;
    }

    // Вывод исходного массива
    printf("\nИсходный массив:\n");
    put_elements(ptr_array, size);

    // Вывод результата
    printf("\nСреднее арифметическое ненулевых элементов:\n");
    put_elements(new_array, 1);

    // Освобождение памяти
    free(ptr_array);
    free(new_array);

    return 0;
}
