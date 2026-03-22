#ifndef SEQUENCE_CPP
#define SEQUENCE_CPP

#include<iostream>
using namespace std;

template <typename T>
class Sequence {
private:
    T* data;        // массив элементов
    size_t size;      // количество элементов

public:
     Sequence() : data(nullptr), size(0){}
     Sequence(T* pointer_na_oldarr, size_t s): data(nullptr), size(0)
     {
        size = s;
        data = new T[size]; 
        for(int i=0; i<size; i++){
            data[i]=pointer_na_oldarr[i];
        }
     }
     Sequence(const Sequence& other) : data(nullptr), size(0)
    {
        if (other.size != 0 && other.data != nullptr) {
            size = other.size;
            data = new T[size];
            for (size_t i = 0; i < size; i++) {
                data[i] = other.data[i];
            }
        }
    }

    ~Sequence()
    {
        delete[] data;
    }

    void Append(T elem){
    int newsize = size + 1;
    T* newdata = new T[newsize];

    for (int i = 0; i < size; i++) newdata[i] = data[i];
    newdata[newsize - 1] = elem;

    delete[] data;
    data = newdata;
    size = newsize;
    }

    void add(int value) 
    {
        T* new_data= new T[size+1];
        for(int i=0; i<size; i++){
            new_data[i]=data[i];
        }
        new_data[size]=value;
        delete[] data;
        data = new_data;
        size = size + 1;
    }

    void print(){
        cout<<"\n";
        for (int i = 0; i < size; i++)
        {
            cout<<data[i]<<" ";
        }
        cout<<"\n";
    }

    T& operator[](int index) 
    {
    return data[index];
    }
    void get(int value){
        cout<<data[value]<<" ";
    }
    
    void pop(int index){
        if(index >= size || index <0){
            throw out_of_range("Index out of range in pop()");
        }
        int new_size=size-1;
        T* new_data=new T[new_size];
        for(int i=0; i<index; i++){
            new_data[i]=data[i];
        }
        for(int i=index+1; i<size; i++){
            new_data[i-1]=data[i];
        }
        delete[] data;
        data=new_data;
        size=new_size;
    }
        
    size_t Size(){ return size;}
    
};