#include <iostream>
#include <queue>
#include <chrono>
#include <iomanip>
#include <vector>
#include <windows.h>  // для QueryPerformanceCounter в VS

using namespace std;
using namespace chrono;

// ==================== ПУНКТ (a) - ПРЯМАЯ ЗАДАЧА ====================
// Найти номер оставшегося человека, если счет начинался с первого

// 1. Реализация через МАССИВ (циклический обход)
int josephus_array_direct(int N, int M) {
    if (N == 1) return 1;

    vector<bool> alive(N + 1, true);  // alive[1..N]
    int remaining = N;
    int current = 1;  // текущая позиция (начинаем с 1)

    while (remaining > 1) {
        // Считаем до M, пропуская уже удаленных
        int count = 0;
        while (count < M) {
            if (alive[current]) {
                count++;
                if (count == M) break;
            }
            current++;
            if (current > N) current = 1;
        }

        // Удаляем текущего человека
        alive[current] = false;
        remaining--;

        // Переходим к следующему живому
        if (remaining > 0) {
            do {
                current++;
                if (current > N) current = 1;
            } while (!alive[current]);
        }
    }

    // Находим последнего живого
    for (int i = 1; i <= N; i++) {
        if (alive[i]) return i;
    }
    return -1;
}

// 2. Реализация через СВЯЗАННЫЙ СПИСОК (циклический)
struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

int josephus_list_direct(int N, int M) {
    if (N == 1) return 1;

    // Создаем циклический список
    Node* head = new Node(1);
    Node* prev = head;
    for (int i = 2; i <= N; i++) {
        Node* node = new Node(i);
        prev->next = node;
        prev = node;
    }
    prev->next = head;  // замыкаем в кольцо

    Node* current = head;
    Node* previous = prev;

    int remaining = N;
    while (remaining > 1) {
        // Идем на M-1 шагов вперед
        for (int i = 1; i < M; i++) {
            previous = current;
            current = current->next;
        }

        // Удаляем current
        previous->next = current->next;
        delete current;
        current = previous->next;
        remaining--;
    }

    int result = current->data;
    delete current;
    return result;
}

// 3. Реализация через СТАНДАРТНУЮ ОЧЕРЕДЬ (queue)
int josephus_queue_direct(int N, int M) {
    if (N == 1) return 1;

    queue<int> q;
    for (int i = 1; i <= N; i++) {
        q.push(i);
    }

    while (q.size() > 1) {
        // Перекладываем M-1 человек из головы в хвост
        for (int i = 1; i < M; i++) {
            q.push(q.front());
            q.pop();
        }
        // Удаляем M-го человека
        q.pop();
    }

    return q.front();
}

// ==================== ПУНКТ (b) - ОБРАТНАЯ ЗАДАЧА ====================
// Найти номер человека, с которого начинался счет,
// если известен номер последнего оставшегося L

// Обобщенная функция для моделирования с произвольного старта
int josephus_with_start(int N, int M, int start) {
    if (N == 1) return start;

    queue<int> q;
    // Заполняем очередь начиная с start
    for (int i = start; i <= N; i++) {
        q.push(i);
    }
    for (int i = 1; i < start; i++) {
        q.push(i);
    }

    while (q.size() > 1) {
        for (int i = 1; i < M; i++) {
            q.push(q.front());
            q.pop();
        }
        q.pop();
    }

    return q.front();
}

// Решение пункта (b) через очередь
int solve_b_queue(int N, int M, int L) {
    // Находим L0 - последний оставшийся при старте с 1
    int L0 = josephus_queue_direct(N, M);

    // Вычисляем стартовую позицию
    // Формула: start = (L - L0 + N - 1) % N + 1
    int start = (L - L0 + N - 1) % N + 1;

    // Обработка случая, когда остаток от деления дал 0
    if (start <= 0) start += N;

    return start;
}

// Решение пункта (b) через массив
int solve_b_array(int N, int M, int L) {
    int L0 = josephus_array_direct(N, M);
    int start = (L - L0 + N - 1) % N + 1;
    if (start <= 0) start += N;
    return start;
}

// Решение пункта (b) через список
int solve_b_list(int N, int M, int L) {
    int L0 = josephus_list_direct(N, M);
    int start = (L - L0 + N - 1) % N + 1;
    if (start <= 0) start += N;
    return start;
}

// ==================== ФУНКЦИИ ДЛЯ ТЕСТИРОВАНИЯ ====================

// Функция для замера времени в Visual Studio
long long get_time_ms() {
    LARGE_INTEGER frequency, time;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&time);
    return (time.QuadPart * 1000) / frequency.QuadPart;
}

void test_performance() {
    cout << "\n========== ТЕСТ ПРОИЗВОДИТЕЛЬНОСТИ ==========\n";
    cout << setw(10) << "N" << setw(10) << "M"
        << setw(20) << "Массив (мс)"
        << setw(20) << "Список (мс)"
        << setw(20) << "Queue (мс)" << endl;
    cout << string(80, '-') << endl;

    // Тестовые данные (для VS берем поменьше, чтобы не ждать долго)
    int test_cases[][2] = { {100, 3}, {500, 5}, {1000, 7}, {2000, 10} };

    for (auto& test : test_cases) {
        int N = test[0];
        int M = test[1];

        // Тест массива
        long long start = get_time_ms();
        int result_array = josephus_array_direct(N, M);
        long long time_array = get_time_ms() - start;

        // Тест списка
        start = get_time_ms();
        int result_list = josephus_list_direct(N, M);
        long long time_list = get_time_ms() - start;

        // Тест очереди
        start = get_time_ms();
        int result_queue = josephus_queue_direct(N, M);
        long long time_queue = get_time_ms() - start;

        cout << setw(10) << N << setw(10) << M
            << setw(20) << time_array
            << setw(20) << time_list
            << setw(20) << time_queue << endl;

        // Проверка корректности (все результаты должны совпадать)
        if (result_array != result_list || result_list != result_queue) {
            cout << "ОШИБКА: результаты не совпадают!\n";
            cout << "  Массив: " << result_array << ", Список: " << result_list
                << ", Queue: " << result_queue << endl;
        }
    }
}

void test_correctness() {
    cout << "\n========== ПРОВЕРКА КОРРЕКТНОСТИ ==========\n";

    // Пункт (a)
    cout << "\n--- Пункт (a) ---\n";
    cout << "N=5, M=3 (начало с 1):\n";
    int res1 = josephus_array_direct(5, 3);
    int res2 = josephus_list_direct(5, 3);
    int res3 = josephus_queue_direct(5, 3);
    cout << "  Массив: " << res1 << endl;
    cout << "  Список: " << res2 << endl;
    cout << "  Queue:  " << res3 << endl;
    cout << "  Ожидаемый результат: 4" << (res1 == 4 ? " ✓" : " ✗") << endl;

    cout << "\nN=7, M=4 (начало с 1):\n";
    res1 = josephus_array_direct(7, 4);
    res2 = josephus_list_direct(7, 4);
    res3 = josephus_queue_direct(7, 4);
    cout << "  Массив: " << res1 << endl;
    cout << "  Список: " << res2 << endl;
    cout << "  Queue:  " << res3 << endl;
    cout << "  Ожидаемый результат: 2" << (res1 == 2 ? " ✓" : " ✗") << endl;

    // Пункт (b)
    cout << "\n--- Пункт (b) ---\n";
    cout << "N=5, M=3, L=4:\n";
    cout << "  Начальный человек (массив): " << solve_b_array(5, 3, 4) << endl;
    cout << "  Начальный человек (список): " << solve_b_list(5, 3, 4) << endl;
    cout << "  Начальный человек (queue):  " << solve_b_queue(5, 3, 4) << endl;
    cout << "  Ожидаемый результат: 1" << (solve_b_queue(5, 3, 4) == 1 ? " ✓" : " ✗") << endl;

    cout << "\nN=5, M=3, L=2:\n";
    int start = solve_b_queue(5, 3, 2);
    cout << "  Начальный человек: " << start << endl;
    // Проверка: если начать с start, то последний должен быть 2
    int last = josephus_with_start(5, 3, start);
    cout << "  Проверка: при старте с " << start << " результат = " << last;
    cout << (last == 2 ? " ✓" : " ✗") << endl;

    cout << "\nN=7, M=3, L=4:\n";
    start = solve_b_queue(7, 3, 4);
    cout << "  Начальный человек: " << start << endl;
    last = josephus_with_start(7, 3, start);
    cout << "  Проверка: при старте с " << start << " результат = " << last;
    cout << (last == 4 ? " ✓" : " ✗") << endl;
}

void test_b_verification() {
    cout << "\n========== ВЕРИФИКАЦИЯ ПУНКТА (b) ==========\n";
    cout << "Проверка для всех возможных стартовых позиций:\n\n";

    int N = 7, M = 3;
    cout << "Для N=" << N << ", M=" << M << ":\n";
    cout << "----------------------------------------\n";

    // Для каждого возможного L (1..N) находим старт
    for (int L = 1; L <= N; L++) {
        int start = solve_b_queue(N, M, L);
        int last = josephus_with_start(N, M, start);

        cout << "  L=" << L << " -> старт с " << start;
        if (last == L) {
            cout << " [OK]\n";
        }
        else {
            cout << " [ОШИБКА: получили " << last << "]\n";
        }
    }
}

// Дополнительная функция: решение через рекуррентную формулу (для сверки)
int josephus_formula(int N, int M) {
    int result = 0;  // для индексации с 0
    for (int i = 2; i <= N; i++) {
        result = (result + M) % i;
    }
    return result + 1;  // возвращаем с нумерацией с 1
}

// ==================== ОСНОВНАЯ ФУНКЦИЯ ====================

int main() {
    // Настройка вывода для русских символов в консоли VS
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "========================================\n";
    cout << "  ЗАДАЧА ИОСИФА ФЛАВИЯ\n";
    cout << "  Три реализации: массив, список, очередь\n";
    cout << "========================================\n";

    // Тест корректности
    test_correctness();

    // Тест производительности
    test_performance();

    // Дополнительная верификация пункта (b)
    test_b_verification();

    // Сравнение с аналитической формулой
    cout << "\n========== СРАВНЕНИЕ С ФОРМУЛОЙ ==========\n";
    for (int N = 10; N <= 50; N += 10) {
        for (int M = 3; M <= 5; M += 2) {
            int formula = josephus_formula(N, M);
            int queue_res = josephus_queue_direct(N, M);
            cout << "N=" << N << ", M=" << M << ": ";
            cout << "формула=" << formula << ", очередь=" << queue_res;
            cout << (formula == queue_res ? " [OK]" : " [ERROR]") << endl;
        }
    }

    // Интерактивный режим
    cout << "\n========== ИНТЕРАКТИВНЫЙ РЕЖИМ ==========\n";
    int choice;
    cout << "Выберите задачу:\n";
    cout << "1 - Пункт (a): найти последнего оставшегося\n";
    cout << "2 - Пункт (b): найти начального человека\n";
    cout << "0 - Выход\n";
    cout << "Ваш выбор: ";
    cin >> choice;

    if (choice == 1) {
        int N, M;
        cout << "Введите N (количество человек): ";
        cin >> N;
        cout << "Введите M (шаг счета): ";
        cin >> M;

        cout << "\nРезультаты (начало с 1):\n";
        cout << "  Через массив: " << josephus_array_direct(N, M) << endl;
        cout << "  Через список: " << josephus_list_direct(N, M) << endl;
        cout << "  Через очередь: " << josephus_queue_direct(N, M) << endl;
        cout << "  Аналитическая формула: " << josephus_formula(N, M) << endl;
    }
    else if (choice == 2) {
        int N, M, L;
        cout << "Введите N (количество человек): ";
        cin >> N;
        cout << "Введите M (шаг счета): ";
        cin >> M;
        cout << "Введите L (номер последнего оставшегося): ";
        cin >> L;

        cout << "\nРезультаты:\n";
        cout << "  Через массив: счет начинался с " << solve_b_array(N, M, L) << endl;
        cout << "  Через список: счет начинался с " << solve_b_list(N, M, L) << endl;
        cout << "  Через очередь: счет начинался с " << solve_b_queue(N, M, L) << endl;

        // Проверка
        int start = solve_b_queue(N, M, L);
        int verification = josephus_with_start(N, M, start);
        cout << "\nПроверка: при старте с " << start << " последний остается " << verification;
        cout << (verification == L ? " [OK]" : " [ERROR]") << endl;
    }

    cout << "\nНажмите Enter для выхода...";
    cin.ignore();
    cin.get();

    return 0;
}