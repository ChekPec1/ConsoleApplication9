#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
#include <iomanip>
#include <functional>
#include <windows.h>

using namespace std;

void bubble_sort(vector<int>& arr) {
    size_t n = arr.size();
    for (size_t i = 0; i < n; ++i) {
        bool swapped = false;
        for (size_t j = 0; j < n - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}
void quicksort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int mid = low + (high - low) / 2;
        swap(arr[mid], arr[high]);
        int pivot = arr[high];
        int i = low - 1;
        for (int j = low; j < high; ++j) {
            if (arr[j] <= pivot) {
                ++i;
                swap(arr[i], arr[j]);
            }
        }
        swap(arr[i + 1], arr[high]);
        int pi = i + 1;
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}
void quicksort_wrapper(vector<int>& arr) {
    if (!arr.empty()) quicksort(arr, 0, arr.size() - 1);
}

void merge(vector<int>& arr, vector<int>& temp, size_t left, size_t mid, size_t right) {
    size_t i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) temp[k++] = arr[i++];
        else temp[k++] = arr[j++];
    }
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];
    for (i = left; i <= right; ++i) arr[i] = temp[i];
}

void merge_sort_internal(vector<int>& arr, vector<int>& temp, size_t left, size_t right) {
    if (left >= right) return;
    size_t mid = left + (right - left) / 2;
    merge_sort_internal(arr, temp, left, mid);
    merge_sort_internal(arr, temp, mid + 1, right);
    merge(arr, temp, left, mid, right);
}

void merge_sort_wrapper(vector<int>& arr) {
    if (arr.size() <= 1) return;
    vector<int> temp(arr.size());
    merge_sort_internal(arr, temp, 0, arr.size() - 1);
}

void builtin_sort(vector<int>& arr) {
    sort(arr.begin(), arr.end());
}

int linear_search(const vector<int>& arr, int target) {
    for (size_t i = 0; i < arr.size(); ++i)
        if (arr[i] == target) return i;
    return -1;
}

int binary_search_custom(const vector<int>& arr, int target) {
    int left = 0, right = arr.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

vector<int> generate_array(size_t size, mt19937& gen) {
    vector<int> arr(size);
    uniform_int_distribution<> dis(1, 1000000);
    for (size_t i = 0; i < size; ++i) arr[i] = dis(gen);
    return arr;
}

double benchmark_sorting(function<void(vector<int>&)> sort_func, size_t size, mt19937& gen, int reps = 5) {
    double total = 0;
    for (int r = 0; r < reps; ++r) {
        auto arr = generate_array(size, gen);
        auto start = chrono::high_resolution_clock::now();
        sort_func(arr);
        auto end = chrono::high_resolution_clock::now();
        total += chrono::duration<double, milli>(end - start).count();
    }
    return total / reps;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    random_device rd;
    mt19937 gen(rd());

    cout << fixed << setprecision(2);
    vector<size_t> sizes = { 1000, 5000, 10000, 50000, 100000 };

    cout << "======================================================================" << endl;
    cout << "РЕЗУЛЬТАТЫ ТЕСТИРОВАНИЯ C++ (время в миллисекундах)" << endl;
    cout << "======================================================================" << endl;
    cout << endl;
    cout << "--- АЛГОРИТМЫ СОРТИРОВКИ ---" << endl << endl;

    cout << left << setw(22) << "Алгоритм" << "| ";
    for (auto s : sizes) cout << right << setw(10) << s << " | ";
    cout << endl;
    cout << string(90, '-') << endl;

    cout << left << setw(22) << "Пузырьковая" << "| ";
    for (auto s : sizes) {
        double t = benchmark_sorting(bubble_sort, s, gen, 5);
        cout << right << setw(10) << t << " | ";
    }
    cout << endl;

    cout << left << setw(22) << "Быстрая" << "| ";
    for (auto s : sizes) {
        double t = benchmark_sorting(quicksort_wrapper, s, gen, 5);
        cout << right << setw(10) << t << " | ";
    }
    cout << endl;

    cout << left << setw(22) << "Слиянием" << "| ";
    for (auto s : sizes) {
        double t = benchmark_sorting(merge_sort_wrapper, s, gen, 5);
        cout << right << setw(10) << t << " | ";
    }
    cout << endl;

    cout << left << setw(22) << "std::sort" << "| ";
    for (auto s : sizes) {
        double t = benchmark_sorting(builtin_sort, s, gen, 5);
        cout << right << setw(10) << t << " | ";
    }
    cout << endl;

    cout << endl << "--- АЛГОРИТМЫ ПОИСКА (на массиве 100000 элементов) ---" << endl << endl;

    auto arr = generate_array(100000, gen);
    auto sorted_arr = arr;
    sort(sorted_arr.begin(), sorted_arr.end());

    double linear_total = 0;
    const int LINEAR_REPS = 10;
    for (int i = 0; i < LINEAR_REPS; ++i) {
        auto start = chrono::high_resolution_clock::now();
        linear_search(arr, -1);
        auto end = chrono::high_resolution_clock::now();
        linear_total += chrono::duration<double, milli>(end - start).count();
    }
    cout << "Линейный поиск (худший случай): " << linear_total / LINEAR_REPS << " мс" << endl;

    double binary_total = 0;
    const int BINARY_REPS = 15;
    uniform_int_distribution<> index_dis(0, sorted_arr.size() - 1);

    for (int i = 0; i < BINARY_REPS; ++i) {
        int target = sorted_arr[index_dis(gen)];
        auto start = chrono::high_resolution_clock::now();
        binary_search_custom(sorted_arr, target);
        auto end = chrono::high_resolution_clock::now();
        binary_total += chrono::duration<double, milli>(end - start).count();
    }
    cout << "Бинарный поиск:                 " << binary_total / BINARY_REPS << " мс" << endl;

    cout << endl << "======================================================================" << endl;
    cout << "ГОТОВО" << endl;

    system("pause");
    return 0;
}
