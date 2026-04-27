#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <chrono>
#include <thread>
#include <string>

struct Vector {
    double x, y, z;
    Vector operator+(const Vector& v) const { return {x + v.x, y + v.y, z + v.z}; }
    Vector operator-(const Vector& v) const { return {x - v.x, y - v.y, z - v.z}; }
    Vector operator*(double d) const { return {x * d, y * d, z * d}; }
    double dot(const Vector& v) const { return x * v.x + y * v.y + z * v.z; }
    Vector normalize() const {
        double mag = std::sqrt(x * x + y * y + z * z);
        return {x / mag, y / mag, z / mag};
    }
};

// Функция пересечения луча со сферой (возвращает дистанцию t)
double intersectSphere(Vector origin, Vector dir, Vector center, double radius) {
    Vector oc = origin - center;
    double b = 2.0 * dir.dot(oc);
    double c = oc.dot(oc) - radius * radius;
    double disc = b * b - 4.0 * c;
    if (disc < 0) return -1.0;
    return (-b - std::sqrt(disc)) / 2.0;
}

int main() {
    const int width = 100, height = 40;
    const double aspect = (double)width / height * 0.5;
    const char* shades = " .:!/r(l1Z4H9W8$@";
    double time = 0;

    while (true) {
        std::string frame = "\x1b[H"; // Возврат курсора
        Vector light = { std::sin(time), -1.0, std::cos(time) };
        light = light.normalize();

        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                double px = (double)x / width * 2.0 - 1.0;
                double py = (double)y / height * 2.0 - 1.0;
                px *= aspect;

                Vector rayOrigin = {0, 0, 0};
                Vector rayDir = Vector{px, py, 1.0}.normalize();

                double minT = 1e10;
                double brightness = 0;

                // 1. Проверка пересечения со сферой
                Vector sCenter = {0, 0, 3};
                double tSphere = intersectSphere(rayOrigin, rayDir, sCenter, 1.0);
                
                // 2. Проверка пересечения с полом (плоскость y = 1)
                double tFloor = -1;
                if (rayDir.y > 0) { // Луч летит вниз
                    tFloor = (1.0 - rayOrigin.y) / rayDir.y;
                }

                // Рендеринг того, что ближе
                if (tSphere > 0 && tSphere < minT) {
                    Vector hit = rayOrigin + rayDir * tSphere;
                    Vector normal = (hit - sCenter).normalize();
                    brightness = std::max(0.0, normal.dot(light * -1.0));
                    minT = tSphere;
                } 
                
                if (tFloor > 0 && tFloor < minT) {
                    Vector hit = rayOrigin + rayDir * tFloor;
                    // Простейшее отражение: пускаем луч от пола к сфере
                    Vector reflectDir = rayDir - Vector{0, 1, 0} * (2.0 * rayDir.y);
                    double tRefl = intersectSphere(hit, reflectDir, sCenter, 1.0);
                    
                    if (tRefl > 0) {
                        brightness = 0.4; // Отражение сферы на полу
                    } else {
                        // Клетчатый пол для наглядности
                        brightness = (int(hit.x * 2 + 1000) % 2 == int(hit.z * 2 + 100) % 2) ? 0.1 : 0.2;
                    }
                    minT = tFloor;
                }

                int index = (int)(brightness * 9);
                frame += shades[std::clamp(index, 0, 9)];
            }
            frame += "\n";
        }
        std::cout << frame;
        time += 0.05;
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
    return 0;
}
