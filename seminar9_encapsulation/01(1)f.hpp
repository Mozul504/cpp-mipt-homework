#include <iostream>
#include <cmath>

// --- Класс точки (предполагается, что он уже есть, но добавим для компиляции) ---
struct Point 
{
    float x = 0.0f;
    float y = 0.0f;
};


// --- Класс окружности ---
class Circle 
{
private:
    Point center_; // Центр окружности
    float radius_; // Радиус

public:
    // 1. Конструктор по умолчанию (единичная окружность в начале координат)
    Circle() 
    {
        center_ = {0.0f, 0.0f};
        radius_ = 1.0f;
    }

    // 2. Конструктор с параметрами
    Circle(const Point& center, float radius) 
    {
        center_ = center;
        setRadius(radius); // Используем сеттер для проверки на отрицательное значение
    }

    // 3. Конструктор копирования
    Circle(const Circle& circle) 
    {
        center_ = circle.center_;
        radius_ = circle.radius_;
    }

    // 4. Геттеры и сеттеры
    const Point& getCenter() const 
    {
        return center_;
    }

    void setCenter(const Point& center) 
    {
        center_ = center;
    }

    float getRadius() const 
    {
        return radius_;
    }

    // Сеттер радиуса с проверкой: отрицательный радиус превращается в 0
    void setRadius(float radius) 
    {
        if (radius < 0.0f) 
        {
            radius_ = 0.0f;
        } 
        else 
        {
            radius_ = radius;
        }
    }

    // 5. Площадь поверхности круга
    float area() const 
    {
        // Число Пи можно взять так, чтобы не зависеть от платформы
        const float PI = std::acos(-1.0f); 
        return PI * radius_ * radius_;
    }

    // 6. Расстояние от точки p до ближайшей точки окружности
    float distance(const Point& p) const 
    {
        // Сначала находим расстояние от точки p до центра окружности
        float dx = p.x - center_.x;
        float dy = p.y - center_.y;
        float distToCenter = std::sqrt(dx * dx + dy * dy);

        // Ближайшая точка на окружности находится на прямой, соединяющей центр и p.
        // Расстояние до границы окружности = |расстояние до центра - радиус|
        return std::abs(distToCenter - radius_);
    }

    // 7. Проверка на пересечение (коллизию) двух кругов
    bool isColliding(const Circle& c) const 
    {
        // Находим расстояние между центрами двух окружностей
        float dx = c.center_.x - center_.x;
        float dy = c.center_.y - center_.y;
        float distBetweenCenters = std::sqrt(dx * dx + dy * dy);

        // Круги пересекаются, если расстояние между их центрами 
        // меньше или равно сумме их радиусов
        return distBetweenCenters <= (radius_ + c.radius_);
    }

    // 8. Перемещение круга на вектор p
    void move(const Point& p) 
    {
        center_.x += p.x;
        center_.y += p.y;
    }
};

// --- Функция main для проверки работы класса ---
int main() 
{
    // Создаем точку с координатами (1, 2)
    Point p1 = {1.0f, 2.0f};
    
    // Создаем круг с центром в p1 и радиусом 3
    Circle c1(p1, 3.0f);
    
    std::cout << "Радиус c1: " << c1.getRadius() << std::endl;
    std::cout << "Площадь c1: " << c1.area() << std::endl;

    // Проверяем сеттер радиуса (отрицательное значение должно стать 0)
    c1.setRadius(-5.0f);
    std::cout << "Радиус c1 после попытки задать -5: " << c1.getRadius() << std::endl;

    // Возвращаем радиус обратно
    c1.setRadius(2.0f);

    // Проверяем distance (точка внутри круга)
    Point p2 = {1.0f, 2.0f}; // Центр круга
    std::cout << "Расстояние от центра до ближайшей точки окружности (должно быть 2): " 
              << c1.distance(p2) << std::endl;

    // Проверяем коллизию
    Circle c2({0.0f, 0.0f}, 2.0f);
    std::cout << "Пересекаются ли c1 и c2? (1 - да, 0 - нет): " 
              << c1.isColliding(c2) << std::endl;

    // Проверяем перемещение
    c1.move({5.0f, 5.0f});
    std::cout << "Новый центр c1: (" << c1.getCenter().x << ", " << c1.getCenter().y << ")" << std::endl;

    return 0;
}
