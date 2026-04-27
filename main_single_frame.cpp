#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
// Импортируем необходимые модули

// Создаем класс вектора
struct Vector {
    double x, y, z; // Ось направления
    Vector operator-(const Vector& v) const { return {x - v.x, y - v.y, z - v.z};}
    double dot(const Vector& v) const { return x * v.x + y * v.y + z * v.z; } // Работа с основными осями пространства
    Vector normalize() const {
        double mag = std::sqrt(x * x + y * y + z * z);
        return {x / mag, y / mag, z / mag}; // mag - длина вектора, которую находят по теореме Пифагора
    }
};

// Основной цикл программы
int main() {
    int width = 80, height = 40; // объявлем переменные, высоту и ширину окна консоли
    double aspect = (double)width / height * 0.5; // корректируем символы для вывода в консоль
    const char* shades = ".:-=*#%@"; // массив градиента яркости
    Vector light = {1.0, -1.0, -1.0}; // настройки направления света
    light = light.normalize();

    // Циклы, через циклы мы производим основные алгоритмы рендеринга и вывода в консоль
    for (int y = 0; y < height; ++y) { // проходимся по y-оси направления пространства
        for (int x = 0; x < width; ++x) { // проходимся по x-оси направления пространства
            // Преобразование координат в диапазон пространства [-1, 0, 1]
            double px = (double)x / width * 2.0 - 1.0; // базовый тип данных, используемый для хранения чисел с плавающей запятой (дробных) двойной точности
            double py = (double)y / height * 2.0 - 1.0;
            px *= aspect;

            Vector dir = {px, py, 1.0}; // направление луча
            dir = dir.normalize();

            // Расчитываем пересчения с объектом в центре
            Vector oc = {0, 0, -3.0};
            double b = 2.0 * dir.dot(oc);
            double c = oc.dot(oc) - 1.0;
            double disc = b * b - 4.0 * c;

            if (disc > 0) { // столкновение лучей света с объектом
                double t = (-b - std::sqrt(disc)) / 2.0;
                Vector hit = {dir.x * t, dir.y * t, dir.z * t + 3.0};
                Vector normal = hit.normalize(); // нормаль для объекта в центре (0,0,3)
                double diff = std::max(0.0, normal.dot({-light.x, -light.y, -light.z}));
                std::cout << shades[(int)(diff * 9)];
            } else {
                std::cout << " "; // если свет не столкнулся с объектом, рисуем пустоту
            }
        }
        std::cout << "\n"; // обновление кадра
    }
    return 0;
}