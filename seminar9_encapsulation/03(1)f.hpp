#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

class Number 
{
private:
    int* data;       // Указатель на массив цифр (хранятся в обратном порядке, база 100)
    size_t size;     // Текущее количество разрядов
    size_t capacity; // Выделенная вместимость

    // Вспомогательный метод для расширения памяти
    void ensureCapacity(size_t newCapacity) 
    {
        if (newCapacity <= capacity) return;
        
        int* newData = new int[newCapacity];
        for (size_t i = 0; i < size; ++i) 
        {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

    // Удаление ведущих нулей
    void trim() 
    {
        while (size > 1 && data[size - 1] == 0) 
        {
            size--;
        }
    }

public:
    // 1. Конструктор по умолчанию
    Number() : size(1), capacity(2) 
    {
        data = new int[capacity];
        data[0] = 0;
    }

    // 2. Конструктор копирования
    Number(const Number& n) : size(n.size), capacity(n.capacity) 
    {
        data = new int[capacity];
        for (size_t i = 0; i < size; ++i) 
        {
            data[i] = n.data[i];
        }
    }

    // 3. Конструктор из строки
    Number(const std::string& str) 
    {
        size = 0;
        capacity = str.length() / 2 + 2;
        data = new int[capacity];

        // Идем с конца строки (младшие разряды) и берем по 2 цифры
        for (int i = static_cast<int>(str.length()); i > 0; i -= 2) 
        {
            int start = (i - 2 >= 0) ? i - 2 : 0;
            std::string chunk = str.substr(start, i - start);
            data[size++] = std::stoi(chunk);
        }
        trim();
    }

    // Деструктор
    ~Number() 
    {
        delete[] data;
    }

    // 4. Оператор присваивания
    Number& operator=(const Number& n) 
    {
        if (this != &n) 
        {
            if (capacity < n.size) 
            {
                delete[] data;
                capacity = n.size;
                data = new int[capacity];
            }
            size = n.size;
            for (size_t i = 0; i < size; ++i) 
            {
                data[i] = n.data[i];
            }
        }
        return *this;
    }

    // 5. Сложение с присваиванием
    Number& operator+=(const Number& n) 
    {
        ensureCapacity(std::max(size, n.size) + 1);
        int carry = 0;
        size_t i = 0;
        
        while (i < size || i < n.size || carry) 
        {
            if (i == size) 
            {
                data[size++] = 0; // Добавляем новый разряд
            }
            int sum = data[i] + (i < n.size ? n.data[i] : 0) + carry;
            data[i] = sum % 100;
            carry = sum / 100;
            i++;
        }
        return *this;
    }

    // 5. Сложение (свободная функция)
    friend Number operator+(Number a, const Number& b) 
    {
        a += b;
        return a;
    }

    // 7. Проверка на четность
    bool isEven() const 
    {
        return data[0] % 2 == 0;
    }

    // 8. Произведение (Умножение в столбик)
    Number operator*(const Number& n) const 
    {
        Number result;
        result.ensureCapacity(size + n.size);
        result.size = size + n.size;

        // Инициализируем нулями
        for (size_t i = 0; i < result.size; ++i) result.data[i] = 0;

        for (size_t i = 0; i < size; ++i) 
        {
            int carry = 0;
            for (size_t j = 0; j < n.size || carry; ++j) 
            {
                int64_t current = result.data[i + j] + 
                                  data[i] * (j < n.size ? n.data[j] : 0) + 
                                  carry;
                result.data[i + j] = current % 100;
                carry = current / 100;
            }
        }
        result.trim();
        return result;
    }

    // Оператор вывода
    friend std::ostream& operator<<(std::ostream& os, const Number& num) 
    {
        os << num.data[num.size - 1]; // Самый старший разряд без ведущих нулей
        for (int i = static_cast<int>(num.size) - 2; i >= 0; --i) 
        {
            os << std::setfill('0') << std::setw(2) << num.data[i];
        }
        return os;
    }
};


class Integer 
{
private:
    std::vector<int> data; // data[0] - младшие 2 цифры

    void trim() 
    {
        while (data.size() > 1 && data.back() == 0) 
        {
            data.pop_back();
        }
    }

public:
    Integer() { data.push_back(0); }

    Integer(const std::string& str) 
    {
        for (int i = static_cast<int>(str.length()); i > 0; i -= 2) 
        {
            int start = (i - 2 >= 0) ? i - 2 : 0;
            std::string chunk = str.substr(start, i - start);
            data.push_back(std::stoi(chunk));
        }
        trim();
    }

    Integer operator+(const Integer& other) const 
    {
        Integer result;
        result.data.clear();
        size_t maxSize = std::max(data.size(), other.data.size());
        result.data.resize(maxSize + 1, 0);
        
        int carry = 0;
        for (size_t i = 0; i < maxSize || carry; ++i) 
        {
            if (i == result.data.size()) result.data.push_back(0);
            int sum = (i < data.size() ? data[i] : 0) + 
                      (i < other.data.size() ? other.data[i] : 0) + carry;
            result.data[i] = sum % 100;
            carry = sum / 100;
        }
        result.trim();
        return result;
    }

    Integer operator*(const Integer& other) const 
    {
        Integer result;
        result.data.assign(data.size() + other.data.size(), 0);

        for (size_t i = 0; i < data.size(); ++i) 
        {
            int carry = 0;
            for (size_t j = 0; j < other.data.size() || carry; ++j) 
            {
                int64_t current = result.data[i + j] + 
                                  data[i] * (j < other.data.size() ? other.data[j] : 0) + 
                                  carry;
                result.data[i + j] = current % 100;
                carry = current / 100;
            }
        }
        result.trim();
        return result;
    }

    bool isEven() const { return data[0] % 2 == 0; }

    friend std::ostream& operator<<(std::ostream& os, const Integer& num) 
    {
        os << num.data.back();
        for (int i = static_cast<int>(num.data.size()) - 2; i >= 0; --i) 
        {
            os << std::setfill('0') << std::setw(2) << num.data[i];
        }
        return os;
    }
};
