#include <iostream>
#include <thread>
#include <vector>
#include <string>
#include <clocale> 

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

//  функция
double f(double x) {
    return sin(x) + cos(x);
}

// Функция для вычисления частичного интеграла в потоке
void calculate_partial_integral(double a, double h, int num_steps, double& result) {
    result = 0.0;
    for (int i = 0; i < num_steps; ++i) {
        double x_mid = a + (i + 0.5) * h;
        result += f(x_mid);
    }
    result *= h;
}

// Основная функция интегрирования с использованием thread
double integrate_std_thread(double a, double b, int num_threads, int total_steps) {
    if (num_threads <= 0 || total_steps <= 0) {
        return 0.0;
    }

    double h = (b - a) / total_steps;

    std::vector<std::thread> threads;
    std::vector<double> partial_results(num_threads, 0.0);

    int base_steps = total_steps / num_threads;
    int extra_steps = total_steps % num_threads;

    int current_step = 0;
    for (int i = 0; i < num_threads; ++i) {
        int steps_this_thread = base_steps + (i < extra_steps ? 1 : 0);
        double thread_a = a + current_step * h;

        threads.emplace_back(calculate_partial_integral,
            thread_a, h, steps_this_thread,
            std::ref(partial_results[i]));

        current_step += steps_this_thread;
    }

    for (auto& thread : threads) {
        thread.join();
    }

    double total_integral = 0.0;
    for (double partial : partial_results) {
        total_integral += partial;
    }

    return total_integral;
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "Russian");

    double a = 0.0;          // нижний предел интегрирования
    double b = M_PI;         // верхний предел интегрирования 
    int num_threads = 4;     // количество потоков 
    int total_steps = 1000; // общее количество шагов

    if (argc >= 4) {
        a = std::stod(argv[1]);
        b = std::stod(argv[2]);
        num_threads = std::stoi(argv[3]);
        if (argc >= 5) {
            total_steps = std::stoi(argv[4]);
        }
    }

    if (num_threads < 1 || num_threads > 8) {
        std::cerr << "Ошибка: количество потоков должно быть от 1 до 8" << std::endl;
        return 1;
    }

    if (a >= b) {
        std::cerr << "Ошибка: верхний предел должен быть больше нижнего" << std::endl;
        return 1;
    }

    auto start_time = std::chrono::high_resolution_clock::now();
    double result = integrate_std_thread(a, b, num_threads, total_steps);
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
    std::cout << "Численное интегрирование методом средних прямоугольников" << std::endl;
    std::cout << "Пределы интегрирования: [" << a << ", " << b << "]" << std::endl;
    std::cout << "Количество потоков: " << num_threads << std::endl;
    std::cout << "Количество шагов: " << total_steps << std::endl;
    std::cout << "Шаг интегрирования: " << (b - a) / total_steps << std::endl;
    std::cout << "Значение интеграла: " << result << std::endl;
    std::cout << "Время вычислений: " << duration.count() << " мкс ("
        << duration.count() / 1000.0 << " мс)" << std::endl;

    return 0;
}
