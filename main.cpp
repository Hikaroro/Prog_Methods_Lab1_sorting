/**
 * @file main.cpp
 * @brief Программа для сравнения алгоритмов сортировки на данных о спортсменах
 * @details Реализует и сравнивает три алгоритма сортировки: вставками, 
 *          пирамидальную и быструю, а также использует стандартную std::sort.
 *          Результаты времени выполнения записываются в CSV файл.
 */

#include "athlete_obg.h"
#include <fstream>
#include <algorithm>
#include <chrono>

/**
 * @brief Функция для демонстрации операторов сравнения
 * @param athl1 Первый спортсмен
 * @param athl2 Второй спортсмен
 */
void compcout (athlete_obg& athl1, athlete_obg& athl2)
{
    std::cout << "== " << (athl1 == athl2) << std::endl;
    std::cout << "!= " << (athl1 != athl2) << std::endl;
    std::cout << " < " << (athl1 < athl2) << std::endl;
    std::cout << "<= " << (athl1 <= athl2) << std::endl;
    std::cout << " > " << (athl1 > athl2) << std::endl;
    std::cout << ">= " << (athl1 >= athl2) << std::endl;
}

/**
 * @brief Сортировка вставками (Insertion Sort)
 * @details Алгоритм сортировки, который строит отсортированную последовательность
 *          путем вставки каждого элемента на правильную позицию.
 *          Сложность: O(n²) в худшем случае, O(n) в лучшем.
 * @tparam T Тип элементов массива (должен поддерживать оператор >)
 * @param a Указатель на массив
 * @param size Размер массива
 */
template<class T> void insert_sort(T a[], long size)
{
    T x;
    long i, j;

    for(i = 1; i < size; i++)
    {
        x = a[i];
        for(j = i-1; j>=0 && a[j]>x; j--)
        {
            a[j+1]=a[j];
        }
        a[j+1] = x;
    }
}

/**
 * @brief Вспомогательная функция для пирамидальной сортировки
 * @details Просеивание элемента вниз для восстановления свойств пирамиды
 * @tparam T Тип элементов
 * @param a Массив
 * @param k Индекс корня поддерева для просеивания
 * @param n Верхняя граница массива
 */
template<class T> void down_heap(T a[], long k, long n)
{
    T new_elem;
    long child;
    new_elem = a[k];

    while (2*k+1 <= n)
    {
        child = 2 * k + 1;
        if ( (child+1) <= n && a[child] < a[child + 1])
            child++;
        if (new_elem >= a[child])
            break;
        a[k] = a[child];
        k = child;
    }
    a[k] = new_elem;
}

/**
 * @brief Пирамидальная сортировка (Heap Sort)
 * @details Алгоритм сортировки, использующий структуру данных "куча".
 *          Сложность: O(n log n) во всех случаях.
 * @tparam T Тип элементов (должен поддерживать оператор <, >)
 * @param a Указатель на массив
 * @param size Размер массива
 */
template<class T> void heap_sort(T a[], long size)
{
    long i;
    T temp;

    // Построение пирамиды
    for (i = size / 2 - 1; i >= 0; i--)
        down_heap(a, i, size - 1);

    // Сортировка
    for (i = size - 1; i > 0; i--)
    {
        std::swap(a[i], a[0]);
        down_heap(a, 0, i-1);
    }
}

/**
 * @brief Быстрая сортировка (Quick Sort)
 * @details Рекурсивный алгоритм сортировки, использующий разделение массива
 *          относительно опорного элемента. Сложность: O(n log n) в среднем,
 *          O(n²) в худшем случае.
 * @tparam T Тип элементов (должен поддерживать операторы <, >)
 * @param a Указатель на массив
 * @param N Размер массива
 */
template<class T> void quick_sort(T a[], long N)
{
    long i = 0, j = N-1;
    T p = a[N/2];

    do
    {
        while(a[i] < p) i++;
        while(a[j] > p) j--;

        if (i <= j)
        {
            std::swap(a[i], a[j]);
            i++; j--;
        }
    } while (i <= j);

    if(j > 0) quick_sort(a, j+1);
    if(N > i) quick_sort(&a[i], N-i);
}

/**
 * @brief Проверка, отсортирован ли массив
 * @tparam T Тип элементов
 * @param a Указатель на массив
 * @param size Размер массива
 * @return true если массив отсортирован по возрастанию
 */
template<class T> bool is_sorted(T a[], long size)
{
    for(int i = 0; i < size-1; i++)
    {
        if(a[i] > a[i+1]) return false;
    }
    return true;
}

/**
 * @brief Главная функция программы
 * @details Выполняет сравнение алгоритмов сортировки на 20 наборах данных
 *          (от 100 до 2000 записей). Для каждого размера выполняет сортировку
 *          каждым алгоритмом и замеряет время выполнения.
 * @return 0 при успешном выполнении
 */
int main()
{   
    std::ifstream db;
    std::ofstream sorted_db;
    std::ofstream time;

    std::chrono::time_point<std::chrono::steady_clock> start, end;
    std::chrono::duration<double, std::milli> diff;

    time.open("time.csv");
    time << "Insert;Heap;Quik;Std;" << std::endl;

    for(int number = 1; number <= 20; number++)
    {
        size_t size = number*100;
        db.open("./database/db" + std::to_string(number) + ".csv");
    
        athlete_obg *athletes = new athlete_obg[size];

        for(int i = 0; i < size; i++) db >> athletes[i];

        // Сортировка вставками
        sorted_db.open("./sorted/insert_sort/db_sorted" + std::to_string(number) + ".csv");
        
        start = std::chrono::steady_clock::now();
        insert_sort(athletes, size);
        end = std::chrono::steady_clock::now();
        diff = end - start;
        time << diff.count() << ';';

        for(int i = 0; i < size; i++) sorted_db << athletes[i] << std::endl;
        sorted_db.close();

        // Перезагрузка данных
        db.seekg(0);
        for(int i = 0; i < size; i++) db >> athletes[i];
        
        // Пирамидальная сортировка
        sorted_db.open("./sorted/heap_sort/db_sorted" + std::to_string(number) + ".csv");
        
        start = std::chrono::steady_clock::now();
        heap_sort(athletes, size);
        end = std::chrono::steady_clock::now();
        diff = end - start;
        time << diff.count() << ';';
        
        for(int i = 0; i < size; i++) sorted_db << athletes[i] << std::endl;
        sorted_db.close();

        // Перезагрузка данных
        db.seekg(0);
        for(int i = 0; i < size; i++) db >> athletes[i];

        // Быстрая сортировка
        sorted_db.open("./sorted/quick_sort/db_sorted" + std::to_string(number) + ".csv");
        
        start = std::chrono::steady_clock::now();
        quick_sort(athletes, size);
        end = std::chrono::steady_clock::now();
        diff = end - start;
        time << diff.count() << ';';
        
        for(int i = 0; i < size; i++) sorted_db << athletes[i] << std::endl;
        sorted_db.close();

        // Перезагрузка данных
        db.seekg(0);
        for(int i = 0; i < size; i++) db >> athletes[i];

        // Стандартная сортировка
        sorted_db.open("./sorted/std_sort/db_sorted" + std::to_string(number) + ".csv");
        
        start = std::chrono::steady_clock::now();
        std::sort(athletes, &athletes[size]);
        end = std::chrono::steady_clock::now();
        diff = end - start;
        
        time << diff.count() << ';';
        for(int i = 0; i < size; i++) sorted_db << athletes[i] << std::endl;
        sorted_db.close();

        delete[] athletes;
        athletes = nullptr;
        db.close();
        sorted_db.close();
        time << std::endl;
    }

    time.close();
    return 0;
}