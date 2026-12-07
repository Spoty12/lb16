
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>

// Заполнение массива случайными числами от -1 до 1
double* full_elements(double* ptr_array, int size)
{
    for (int i = 0; i < size; i++)
    {
        ptr_array[i] = (double)rand() / RAND_MAX * 2 - 1;
    }

    return ptr_array;
}

// Вывод элементов массива
int put_elements(double* ptr_array, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("%.2lf ", ptr_array[i]);
    }

    printf("\n");
    return 0;
}

// Удаление всех элементов, меньших среднего арифметического
int delete_k(double* ptr_arr, int size)
{
    double sum = 0;
    double average;
    int new_size = 0;

    // Вычисление суммы элементов
    for (int i = 0; i < size; i++)
    {
        sum += ptr_arr[i];
    }

    average = sum / size;

    printf("\nСреднее арифметическое: %.2lf\n", average);

    // Удаление элементов, меньших среднего
    for (int i = 0; i < size; i++)
    {
        if (ptr_arr[i] >= average)
        {
            ptr_arr[new_size] = ptr_arr[i];
            new_size++;
        }
    }

    return new_size;
}

// Вставка -999 перед первым отрицательным элементом
int insert_element(double** ptr_arr, int size)
{
    int k = -1;

    // Поиск первого отрицательного элемента
    for (int i = 0; i < size; i++)
    {
        if ((*ptr_arr)[i] < 0)
        {
            k = i;
            break;
        }
    }

    if (k == -1)
    {
        printf("\nОтрицательных элементов нет. Вставка невозможна.\n");
        return size;
    }

    // Выделение дополнительной памяти
    double* new_array = (double*)realloc(*ptr_arr,
        (size + 1) * sizeof(double));

    if (new_array == NULL)
    {
        printf("Ошибка выделения памяти!\n");
        return size;
    }

    *ptr_arr = new_array;

    // Сдвиг элементов вправо
    for (int i = size; i > k; i--)
    {
        (*ptr_arr)[i] = (*ptr_arr)[i - 1];
    }

    // Вставка числа -999
    (*ptr_arr)[k] = -999;

    return size + 1;
}

int main()
{
    setlocale(LC_ALL, "RUS");
    srand((unsigned int)time(NULL));

    int size;
    double* ptr_array;

    printf("Введите размер массива: ");
    scanf("%d", &size);

    if (size <= 0)
    {
        printf("Ошибка! Размер массива должен быть больше нуля.\n");
        return -1;
    }

    // Выделение памяти
    ptr_array = (double*)malloc(size * sizeof(double));

    if (ptr_array == NULL)
    {
        printf("Ошибка выделения памяти!\n");
        return -1;
    }

    // Заполнение массива
    full_elements(ptr_array, size);

    printf("\nИсходный массив:\n");
    put_elements(ptr_array, size);

    // Удаление элементов
    size = delete_k(ptr_array, size);

    printf("\nМассив после удаления элементов:\n");
    put_elements(ptr_array, size);

    // Вставка числа -999
    int new_size = insert_element(&ptr_array, size);

    if (new_size != size)
    {
        size = new_size;
    }

    printf("\nМассив после вставки -999:\n");
    put_elements(ptr_array, size);

    // Освобождение памяти
    free(ptr_array);

    return 0;
}
