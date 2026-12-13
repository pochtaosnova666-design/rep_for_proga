#include <iostream>
#include <random>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <limits>
#include <utility>
using namespace std;

const int N = 100;

int readNumber() {
    int x;
    while (!(cin >> x)) {
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Введите целое число: ";
    }
    return x;
}

void printArray(int a[]) {
    for (int i = 0; i < N; i++) {
        cout << a[i] << " ";
        if ((i + 1) % 10 == 0) cout << endl;
    }
}

void copyArray(int a[], int b[]) {
    for (int i = 0; i < N; i++) {
        b[i] = a[i];
    }
}

long long timeNow() {
    auto t = chrono::steady_clock::now();
    return chrono::duration_cast<chrono::nanoseconds>(t.time_since_epoch()).count();
}

void bubbleSort(int a[]) {
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - i - 1; j++) {
            if (a[j] > a[j + 1]) swap(a[j], a[j + 1]);
        }
    }
}

void insertionSort(int a[]) {
    for (int i = 1; i < N; i++) {
        int x = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > x) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = x;
    }
}

void selectionSort(int a[]) {
    for (int i = 0; i < N - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < N; j++) {
            if (a[j] < a[minIndex]) minIndex = j;
        }
        swap(a[i], a[minIndex]);
    }
}

void gnomeSort(int a[]) {
    int i = 1;
    while (i < N) {
        if (i == 0 || a[i - 1] <= a[i]) {
            i++;
        } else {
            swap(a[i - 1], a[i]);
            i--;
        }
    }
}

void quickSort(int a[], int left, int right) {
    int i = left, j = right;
    int pivot = a[(left + right) / 2];
    while (i <= j) {
        while (a[i] < pivot) i++;
        while (a[j] > pivot) j--;
        if (i <= j) {
            swap(a[i], a[j]);
            i++;
            j--;
        }
    }
    if (left < j) quickSort(a, left, j);
    if (i < right) quickSort(a, i, right);
}

void compareSorts(int a[]) {
    int b[N];
    // Перед каждой сортировкой возвращаем исходный порядок чисел.
    copyArray(a, b);
    long long start = timeNow();
    bubbleSort(b);
    long long t = timeNow() - start;
    cout << "Пузырьковая: " << t << " нс" << endl;

    copyArray(a, b);
    start = timeNow();
    insertionSort(b);
    t = timeNow() - start;
    cout << "Вставками: " << t << " нс" << endl;

    copyArray(a, b);
    start = timeNow();
    selectionSort(b);
    t = timeNow() - start;
    cout << "Выбором: " << t << " нс" << endl;

    copyArray(a, b);
    start = timeNow();
    gnomeSort(b);
    t = timeNow() - start;
    cout << "Гномья: " << t << " нс" << endl;

    copyArray(a, b);
    start = timeNow();
    quickSort(b, 0, N - 1);
    t = timeNow() - start;
    cout << "Быстрая: " << t << " нс" << endl;
    cout << "Отсортированный массив:" << endl;
    printArray(b);
}

void showMinMax(int a[], int sorted[]) {
    long long start = timeNow();
    int minimum = a[0], maximum = a[0];
    for (int i = 1; i < N; i++) {
        if (a[i] < minimum) minimum = a[i];
        if (a[i] > maximum) maximum = a[i];
    }
    long long t = timeNow() - start;
    cout << "Исходный массив: min = " << minimum << ", max = " << maximum;
    cout << ", время: " << t << " нс" << endl;

    start = timeNow();
    minimum = sorted[0];
    maximum = sorted[N - 1];
    t = timeNow() - start;
    cout << "Отсортированный массив: min = " << minimum << ", max = " << maximum;
    cout << ", время: " << t << " нс" << endl;
}

void findAverage(int a[], int sorted[]) {
    int average = (int)round((sorted[0] + sorted[N - 1]) / 2.0);
    cout << "Среднее минимума и максимума: " << average << endl;
    int count = 0;
    cout << "Индексы в исходном массиве: ";
    for (int i = 0; i < N; i++) {
        if (a[i] == average) {
            cout << i << " ";
            count++;
        }
    }
    if (count == 0) cout << "нет совпадений";
    cout << endl << "Количество: " << count << endl;
}

bool linearSearch(int a[], int x) {
    for (int i = 0; i < N; i++) {
        if (a[i] == x) return true;
    }
    return false;
}

bool binarySearch(int a[], int x) {
    int left = 0, right = N - 1;
    while (left <= right) {
        int middle = (left + right) / 2;
        if (a[middle] == x) return true;
        if (a[middle] < x) left = middle + 1;
        else right = middle - 1;
    }
    return false;
}

void compareSearch(int sorted[]) {
    cout << "Введите число для поиска: ";
    int x = readNumber();
    long long linearTime = 0, binaryTime = 0;
    bool linearFound = false, binaryFound = false;
    for (int i = 0; i < 1000; i++) {
        long long start = timeNow();
        linearFound = linearSearch(sorted, x);
        linearTime += timeNow() - start;

        start = timeNow();
        binaryFound = binarySearch(sorted, x);
        binaryTime += timeNow() - start;
    }
    cout << "Линейный поиск: " << (linearFound ? "найдено" : "не найдено");
    cout << ", в среднем " << linearTime / 1000.0 << " нс" << endl;
    cout << "Бинарный поиск: " << (binaryFound ? "найдено" : "не найдено");
    cout << ", в среднем " << binaryTime / 1000.0 << " нс" << endl;
}

int main() {
    int a[N], sorted[N];
    mt19937 gen(random_device{}());
    uniform_int_distribution<int> number(-99, 99);
    bool ready = false;

    while (true) {
        cout << "\n1. Заполнить случайными числами\n"
             << "2. Ввести массив вручную\n"
             << "3. Показать массив\n"
             << "4. Сравнить пять сортировок\n"
             << "5. Минимум и максимум\n"
             << "6. Среднее минимума и максимума\n"
             << "7. Количество элементов меньше a\n"
             << "8. Количество элементов больше b\n"
             << "9. Линейный и бинарный поиск\n"
             << "10. Поменять два элемента местами\n"
             << "0. Выход\nВаш выбор: ";
        int action = readNumber();
        if (action == 0) break;
        if (action < 0 || action > 10) {
            cout << "Нет такого пункта." << endl;
            continue;
        }
        if (action == 1 || action == 2) {
            if (action == 1) {
                for (int i = 0; i < N; i++) a[i] = number(gen);
            } else {
                cout << "Введите 100 целых чисел от -99 до 99:" << endl;
                for (int i = 0; i < N; i++) {
                    a[i] = readNumber();
                    while (a[i] < -99 || a[i] > 99) {
                        cout << "Повторите ввод элемента с индексом " << i << ": ";
                        a[i] = readNumber();
                    }
                }
            }
            copyArray(a, sorted);
            quickSort(sorted, 0, N - 1);
            ready = true;
            printArray(a);
            continue;
        }
        if (!ready) {
            cout << "Сначала заполните массив." << endl;
            continue;
        }
        if (action == 3) printArray(a);
        if (action == 4) compareSorts(a);
        if (action == 5) showMinMax(a, sorted);
        if (action == 6) findAverage(a, sorted);
        if (action == 7) {
            cout << "Введите a: ";
            int x = readNumber();
            int count = 0;
            while (count < N && sorted[count] < x) count++;
            cout << "Меньше a: " << count << endl;
        }
        if (action == 8) {
            cout << "Введите b: ";
            int x = readNumber();
            int count = 0;
            while (count < N && sorted[N - 1 - count] > x) count++;
            cout << "Больше b: " << count << endl;
        }
        if (action == 9) compareSearch(sorted);
        if (action == 10) {
            cout << "Введите два индекса от 0 до 99: ";
            int i = readNumber();
            int j = readNumber();
            if (i < 0 || i >= N || j < 0 || j >= N) {
                cout << "Неверные индексы." << endl;
                continue;
            }
            swap(a[i], a[j]);
            printArray(a);
        }
    }
    return 0;
}
