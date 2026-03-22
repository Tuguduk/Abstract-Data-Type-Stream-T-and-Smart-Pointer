#ifndef SEQUENCE-FIXED_CPP
#define SEQUENCE-FIXED_CPP

#include <iostream>
#include <stdexcept>

template <typename T>
class Sequence {
private:
    T* data;
    size_t size;

public:
    Sequence() : data(nullptr), size(0) {}
    
    Sequence(T* pointer_na_oldarr, size_t s) : data(nullptr), size(0) {
        size = s;
        data = new T[size];
        for(int i = 0; i < size; i++) {
            data[i] = pointer_na_oldarr[i];
        }
    }
    
    Sequence(const Sequence& other) : data(nullptr), size(0) {
        size = other.size;
        if(size > 0) {
            data = new T[size];
            for(size_t i = 0; i < size; i++) {
                data[i] = other.data[i];
            }
        }
    }
    
    ~Sequence() {
        delete[] data;
    }
    
    Sequence& operator=(const Sequence& other) {
        if(this != &other) {
            delete[] data;
            size = other.size;
            if(size > 0) {
                data = new T[size];
                for(size_t i = 0; i < size; i++) {
                    data[i] = other.data[i];
                }
            } else {
                data = nullptr;
            }
        }
        return *this;
    }
    
    void Append(T value) {
        T* new_data = new T[size + 1];
        for(size_t i = 0; i < size; i++) {
            new_data[i] = data[i];
        }
        new_data[size] = value;
        delete[] data;
        data = new_data;
        size++;
    }
    
    void pop(size_t index) {
        if(index >= size || index < 0) {
            throw std::out_of_range("Index out of range in pop()");
        }
        int new_size = size - 1;
        T* new_data = new T[new_size];
        for(int i = 0; i < index; i++) {
            new_data[i] = data[i];
        }
        for(int i = index; i < new_size; i++) {
            new_data[i] = data[i + 1];
        }
        delete[] data;
        data = new_data;
        size = new_size;
    }
    
    size_t Size() const {
        return size;
    }
    
    void print() const {
        for(size_t i = 0; i < size; i++) {
            std::cout << data[i] << " ";
        }
        std::cout << std::endl;
    }
    
    T& operator[](size_t index) {
        if(index >= size) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }
    
    const T& operator[](size_t index) const {
        if(index >= size) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }
};

#endif // SEQUENCE_CPP
