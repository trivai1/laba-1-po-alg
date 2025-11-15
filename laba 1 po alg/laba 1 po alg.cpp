#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <iomanip>
#include <string>
#include <locale>  // Для установки локали

using namespace std;

// Глобальные переменные для подсчета операций
int comparisons = 0;
int swaps = 0;
    
void reset_counters() {
    comparisons = 0;    
    swaps = 0;
}

// 1. Сортировка вставками O(n^2)
void insertion_sort(vector<int>& arr) {
    reset_counters();
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0) {
            comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                swaps++;
                j--;
            }
            else {
                break;
            }
        }
        arr[j + 1] = key;
        if (j + 1 != i) {
            swaps++;
        }
    }
}

// 2. Сортировка  пузырек O(n^2)
void bubble_sort(vector<int>& arr) {
    reset_counters();
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swaps++;
            }
        }
    }
}

// 3. Сортировка выбором O(n^2)
void selection_sort(vector<int>& arr) {
    reset_counters();
    int n = arr.size();
    for (int i = 0; i < n; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            swap(arr[i], arr[min_idx]);
            swaps++;
        }
    }
}

// 4. Бинарная вставка O(n^2)
void binary_insertion_sort(vector<int>& arr) {
    reset_counters();
    int n = arr.size();

    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int left = 0, right = i - 1;

        // Бинарный поиск позиции для вставки
        while (left <= right) {
            comparisons++;
            int mid = left + (right - left) / 2;
            if (arr[mid] > key) {
                right = mid - 1;
            }
            else {
                left = mid + 1;
            }
        }

        // Сдвиг элементов
        for (int j = i - 1; j >= left; j--) {
            arr[j + 1] = arr[j];
            swaps++;
        }

        arr[left] = key;
        if (left != i) {
            swaps++;
        }
    }
}

// 5. Шейкер-сортировкыыыа O(n^2)
void shaker_sort(vector<int>& arr) {
    reset_counters();
    int n = arr.size();
    int left = 0;
    int right = n - 1;

    while (left <= right) {
        // Проход слева направо
        for (int i = left; i < right; i++) {
            comparisons++;
            if (arr[i] > arr[i + 1]) {
                swap(arr[i], arr[i + 1]);
                swaps++;
            }
        }
        right--;

        // Проход справа налево
        for (int i = right; i > left; i--) {
            comparisons++;
            if (arr[i - 1] > arr[i]) {
                swap(arr[i], arr[i - 1]);
                swaps++;
            }
        }
        left++;
    }
}

// 6. Сортировка Шелла O(n^2)
void shell_sort(vector<int>& arr) {
    reset_counters();
    int n = arr.size();

    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j = i;
            while (j >= gap) {
                comparisons++;
                if (arr[j - gap] > temp) {
                    arr[j] = arr[j - gap];
                    swaps++;
                    j -= gap;
                }
                else {
                    break;
                }
            }
            arr[j] = temp;
            if (j != i) {
                swaps++;
            }
        }
    }
}

// 7. Пирамидальная сортировка O(n log n)   высота дерева Log(2) n   работа на каждом уровне  O(n)
void heapify(vector<int>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n) {
        comparisons++;
        if (arr[left] > arr[largest]) {
            largest = left;
        }
    }

    if (right < n) {
        comparisons++;
        if (arr[right] > arr[largest]) {
            largest = right;
        }
    }

    if (largest != i) {
        swap(arr[i], arr[largest]);
        swaps++;
        heapify(arr, n, largest);
    }
}

void heap_sort(vector<int>& arr) {
    reset_counters();
    int n = arr.size();

    // Построение кучи
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }

    // Извлечение элементов из кучи
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        swaps++;
        heapify(arr, i, 0);
    }
}

// 8. Быстрая сортировка O(n^2)(если pivot плох) 
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        comparisons++;
        if (arr[j] <= pivot) {
            i++;
            if (i != j) {
                swap(arr[i], arr[j]);
                swaps++;
            }
        }
    }

    if (i + 1 != high) {
        swap(arr[i + 1], arr[high]);
        swaps++;
    }
    return i + 1;
}

void quick_sort_helper(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort_helper(arr, low, pi - 1);
        quick_sort_helper(arr, pi + 1, high);
    }
}

void quick_sort(vector<int>& arr) {
    reset_counters();
    quick_sort_helper(arr, 0, arr.size() - 1);
}

// Генерация массивов
void generate_arrays(vector<int>& sorted_arr, vector<int>& reversed_arr, vector<int>& random_arr, int size = 200) {
    
    sorted_arr.resize(size);
    for (int i = 0; i < size; i++) {
        sorted_arr[i] = i + 1;
    }

    
    reversed_arr.resize(size);
    for (int i = 0; i < size; i++) {
        reversed_arr[i] = size - i;
    }

    
    random_arr = sorted_arr;
    random_device rd;
    mt19937 g(rd());
    shuffle(random_arr.begin(), random_arr.end(), g);
}

// Вспомогательная функция для форматирования вывода
string format_counters(int comp, int swp) {
    return to_string(comp) + "/" + to_string(swp);
}

// Функц тест  метода сортировки
void test_sort_method(const string& method_name, void (*sort_func)(vector<int>&),
    const vector<int>& original_sorted,
    const vector<int>& original_reversed,
    const vector<int>& original_random) {

    vector<int> arr; 

    cout << left << setw(25) << method_name;

    // Тест на  массиве
    arr = original_sorted;
    sort_func(arr);
    cout << setw(20) << format_counters(comparisons, swaps);

    // Тест на обратном 
    arr = original_reversed;
    sort_func(arr);
    cout << setw(20) << format_counters(comparisons, swaps);

    // Тест на случайном 
    arr = original_random;
    sort_func(arr);
    cout << setw(20) << format_counters(comparisons, swaps);

    cout << endl;
}

int main() {
   
    setlocale(LC_ALL, "Russian");

    // Генер массив
    vector<int> sorted_arr, reversed_arr, random_arr;
    generate_arrays(sorted_arr, reversed_arr, random_arr, 200);

    cout << "Сравнение методов сортировки (сравнения/перестановки)" << endl;
    cout << "=" << string(90, '=') << endl;
    cout << left << setw(25) << "Метод сортировки"
        << setw(20) << "Упорядоченный"
        << setw(20) << "Обратный"
        << setw(20) << "Случайный" << endl;
    cout << "-" << string(90, '-') << endl;

    // Тестирование всех методов сортировки
    test_sort_method("Сортировка вставками", insertion_sort, sorted_arr, reversed_arr, random_arr);
    test_sort_method("Сортировка пузырек", bubble_sort, sorted_arr, reversed_arr, random_arr);
    test_sort_method("Сортировка выбором", selection_sort, sorted_arr, reversed_arr, random_arr);
    test_sort_method("Бинарная вставка", binary_insertion_sort, sorted_arr, reversed_arr, random_arr);
    test_sort_method("Шейкер-сортировка", shaker_sort, sorted_arr, reversed_arr, random_arr);
    test_sort_method("Сортировка Шелла", shell_sort, sorted_arr, reversed_arr, random_arr);
    test_sort_method("Пирамидальная", heap_sort, sorted_arr, reversed_arr, random_arr);
    test_sort_method("Быстрая сортировка", quick_sort, sorted_arr, reversed_arr, random_arr);

    return 0;
}