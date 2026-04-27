#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <chrono>
#include <thread>

struct Vector {
    double x, y, z;
    Vector operator-(const Vector& v) const { return {x - v.x, y - v.y, z - v.z}; }
    double dot(const Vector& v) const { return x * v.x + y * v.y + z * v.z; }
    Vector normalize() const {
        double mag = std::sqrt(x * x + y * y + z * z);
        return {x / mag, y / mag, z / mag};
    }
};

int main() {
    int width = 80, height = 40;
    double aspect = (double)width / height * 0.5;
    const char* shades = " .:-=+*#%@";
    
    double time = 1; // Переменная для анимации

    while (true) {

        // Меняем направление света в зависимости от времени
        // Свет будет вращаться по кругу
        Vector light = { std::sin(time), -0.5, std::cos(time) };
        light = light.normalize();

        std::string frame = ""; // Накапливаем кадр в строку для быстрого вывода

        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                double px = (double)x / width * 2.0 - 1.0;
                double py = (double)y / height * 2.0 - 1.0;
                px *= aspect;

                Vector dir = {px, py, 1.0};
                dir = dir.normalize();
                
                Vector oc = {0, 0, -3.0};
                double b = 2.0 * dir.dot(oc);
                double c = oc.dot(oc) - 1.0;
                double disc = b * b - 4.0 * c;

                if (disc > 0) {
                    double t = (-b - std::sqrt(disc)) / 2.0;
                    Vector hit = {dir.x * t, dir.y * t, dir.z * t + 3.0};
                    Vector normal = hit.normalize();
                    double diff = std::max(0.0, normal.dot({-light.x, -light.y, -light.z}));
                    frame += shades[(int)(diff * 9)];
                } else {
                    frame += " ";
                }
            }
            frame += "\n";
        }
        
        std::cout << frame; // Выводим весь кадр сразу
        time += 0.05; // Скорость анимации
        std::this_thread::sleep_for(std::chrono::milliseconds(20)); // Пауза для стабильного FPS
    }

    return 0;
}
