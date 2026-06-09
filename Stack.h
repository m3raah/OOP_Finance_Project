#ifndef STACK_H
#define STACK_H

#include "Exception.h"

namespace FinanceApp {
    template <typename T>
    class Stack {
    private:
        T* array;
        int capacity;
        int topIndex;

        void resize() {
            capacity *= 2;
            T* newArray = new T[capacity];
            for (int i = 0; i <= topIndex; ++i) newArray[i] = array[i];
            delete[] array;
            array = newArray;
        }

    public:
        Stack() : capacity(10), topIndex(-1) {
            array = new T[capacity];
        }
        ~Stack() { delete[] array; }

        void push(const T& element) {
            if (topIndex >= capacity - 1) resize();
            array[++topIndex] = element;
        }

        T pop() {
            if (isEmpty()) throw FinanceException("Стек пуст! Нечего отменять.");
            return array[topIndex--];
        }

        bool isEmpty() const { return topIndex == -1; }
    };
}

#endif