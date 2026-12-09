#include <iostream>
#include <cmath>

class Vector2f 
{
private:
    float x_;
    float y_;

public:
    // Конструктор по умолчанию и с параметрами
    Vector2f(float x = 0.0f, float y = 0.0f) : x_(x), y_(y) {}

    // --- Методы класса (изменяют текущий вектор) ---
    
    Vector2f& operator+=(const Vector2f& other) 
    {
        x_ += other.x_;
        y_ += other.y_;
        return *this;
    }

    Vector2f& operator-=(const Vector2f& other) 
    {
        x_ -= other.x_;
        y_ -= other.y_;
        return *this;
    }

    Vector2f& operator*=(float scalar) 
    {
        x_ *= scalar;
        y_ *= scalar;
        return *this;
    }

    // Добавлено для того, чтобы работал тестовый код (a /= 5)
    Vector2f& operator/=(float scalar) 
    {
        x_ /= scalar;
        y_ /= scalar;
        return *this;
    }

    // --- Свободные функции (друзья класса) ---
    // Для передачи векторов используем константные ссылки (const Vector2f&)

    // Сложение
    friend Vector2f operator+(const Vector2f& a, const Vector2f& b) 
    {
        return Vector2f(a.x_ + b.x_, a.y_ + b.y_);
    }

    // Вычитание
    friend Vector2f operator-(const Vector2f& a, const Vector2f& b) 
    {
        return Vector2f(a.x_ - b.x_, a.y_ - b.y_);
    }

    // Умножение вектора на число
    friend Vector2f operator*(const Vector2f& v, float scalar) 
    {
        return Vector2f(v.x_ * scalar, v.y_ * scalar);
    }

    // Умножение числа на вектор
    friend Vector2f operator*(float scalar, const Vector2f& v) 
    {
        return v * scalar; // Переиспользуем предыдущий оператор
    }

    // Скалярное произведение (возвращает float, а не вектор)
    friend float operator*(const Vector2f& a, const Vector2f& b) 
    {
        return a.x_ * b.x_ + a.y_ * b.y_;
    }

    // Унарный минус
    friend Vector2f operator-(const Vector2f& v) 
    {
        return Vector2f(-v.x_, -v.y_);
    }

    // Унарный плюс
    friend Vector2f operator+(const Vector2f& v) 
    {
        return v;
    }

    // Проверка на равенство (используем эпсилон для float)
    friend bool operator==(const Vector2f& a, const Vector2f& b) 
    {
        const float eps = 1e-6f; // Погрешность
        return std::abs(a.x_ - b.x_) < eps && std::abs(a.y_ - b.y_) < eps;
    }

    // Проверка на неравенство
    friend bool operator!=(const Vector2f& a, const Vector2f& b) 
    {
        return !(a == b);
    }

    // Вывод в поток (формат "(x, y)")
    friend std::ostream& operator<<(std::ostream& os, const Vector2f& v) 
    {
        os << "(" << v.x_ << ", " << v.y_ << ")";
        return os;
    }

    // Ввод из потока
    friend std::istream& operator>>(std::istream& is, Vector2f& v) 
    {
        is >> v.x_ >> v.y_;
        return is;
    }
};

// --- Тестовый код из задания ---
int main() 
{
    Vector2f a = {1.0, 2.0};
    Vector2f b = {4.0, -1.0};
    
    std::cout << "a = " << a << std::endl << "b = " << b << std::endl;
    
    std::cout << "a + b = " << a + b << std::endl;
    
    std::cout << "-a = " << -a << std::endl;
    
    std::cout << "Scalar product of a and b = " << a * b << std::endl;
    
    a /= 5;
    std::cout << "a after a /= 5: " << a << std::endl;
    
    a += b;
    std::cout << "a after a+= b: " << a << std::endl;

    return 0;
}
