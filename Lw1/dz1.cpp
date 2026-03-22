#include <iostream>

template <typename T>
class SmartP
{
private:
    T* ptr;
    size_t* count_of_links;
    bool is_array;

    // Правильный deleter - работает и с массивами, и с отдельными объектами
    void deleter() {
        if (ptr) {
            if (is_array) {
                delete[] ptr;  // Для массивов
            } else {
                delete ptr;    // Для отдельных объектов
            }
            ptr = nullptr;
        }
        if (count_of_links) {
            delete count_of_links;
            count_of_links = nullptr;
        }
    }

    // Уменьшение счетчика и удаление при необходимости
    void dec_and_destroy() {
        if (!count_of_links) return;

        if (*count_of_links > 0) {
            (*count_of_links)--;
        }

        if (*count_of_links == 0) {
            deleter();
        }
    }

public:
    // Конструктор по умолчанию
    SmartP() : ptr(nullptr), count_of_links(nullptr), is_array(false) {}

    // Конструктор для единичного объекта
    SmartP(T* p) : ptr(p), count_of_links(nullptr), is_array(false) {
        if (ptr) {
            count_of_links = new size_t(1);
        }
    }

    // Конструктор для массива (второй параметр true = это массив)
    SmartP(T* p, bool arr) : ptr(p), count_of_links(nullptr), is_array(arr) {
        if (ptr) {
            count_of_links = new size_t(1);
        }
    }

    // Конструктор копирования
    SmartP(const SmartP& other) : ptr(other.ptr), count_of_links(other.count_of_links), is_array(other.is_array) {
        if (count_of_links) {
            (*count_of_links)++;
        }
    }

    // Move конструктор
    SmartP(SmartP&& other) noexcept 
        : ptr(other.ptr), count_of_links(other.count_of_links), is_array(other.is_array) {
        other.ptr = nullptr;
        other.count_of_links = nullptr;
        other.is_array = false;
    }

    // Деструктор
    ~SmartP() {
        dec_and_destroy();
    }

    // Оператор присваивания (копирование)
    SmartP& operator=(const SmartP& other) {
        if (this == &other) return *this;

        if (other.count_of_links) {
            (*other.count_of_links)++;
        }
        dec_and_destroy();

        ptr = other.ptr;
        count_of_links = other.count_of_links;
        is_array = other.is_array;

        return *this;
    }

    // Оператор присваивания (перемещение)
    SmartP& operator=(SmartP&& other) noexcept {
        if (this == &other) return *this;

        dec_and_destroy();

        ptr = other.ptr;
        count_of_links = other.count_of_links;
        is_array = other.is_array;

        other.ptr = nullptr;
        other.count_of_links = nullptr;
        other.is_array = false;

        return *this;
    }

    // Оператор разыменования (для одного объекта)
    T& operator*() const {
        return *ptr;
    }

    // Оператор индексации (для массива)
    T& operator[](size_t index) const {
        return ptr[index];
    }

    // Получить указатель
    T* get() const {
        return ptr;
    }

    // Получить количество ссылок
    size_t get_count() const {
        return count_of_links ? *count_of_links : 0;
    }

    // Сброс (удаление текущего объекта)
    void reset() {
        dec_and_destroy();
        ptr = nullptr;
        count_of_links = nullptr;
        is_array = false;
    }

    // Сброс с новым значением (для одного объекта)
    void reset(T* p) {
        dec_and_destroy();
        ptr = p;
        is_array = false;

        if (p) {
            count_of_links = new size_t(1);
        } else {
            count_of_links = nullptr;
        }
    }

    // Сброс с новым значением (для массива)
    void reset(T* p, bool arr) {
        dec_and_destroy();
        ptr = p;
        is_array = arr;

        if (p) {
            count_of_links = new size_t(1);
        } else {
            count_of_links = nullptr;
        }
    }
};
