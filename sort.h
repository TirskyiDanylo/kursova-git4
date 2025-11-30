#pragma once
#include <cstring>
#include <algorithm>
#include <iostream>

using namespace std;

template <typename T>
void swap(T* a, T* b) {
    T t = *a;
    *a = *b;
    *b = t;
}

template <typename T>
bool is_less_or_equal(T a, T b) {
    return a <= b;
}

template <>
bool is_less_or_equal<char*>(char* a, char* b) {
    return std::strcmp(a, b) <= 0;
}

template <typename T>
bool is_sorted(T* arr, int size) {
    if (size <= 1) return true;
    for (int i = 0; i < size - 1; i++) {
        if (!is_less_or_equal(arr[i], arr[i + 1])) return false;
    }
    return true;
}

template <typename T>
bool is_sorted(T* arr, size_t size) {
    return is_sorted(arr, (int)size);
}

template <typename T>
bool is_sorted(T* first, T* last) {
    return std::is_sorted(first, last);
}

template <typename T>
T* partition(T* low, T* high) {
    T pivot = *high;
    T* i = (low - 1);

    for (T* j = low; j <= high - 1; j++) {
        if (is_less_or_equal(*j, pivot)) {
            i++;
            swap(i, j);
        }
    }
    swap(i + 1, high);
    return (i + 1);
}

template <typename T>
void quick_sort_internal(T* low, T* high) {
    if (low < high) {
        T* pi = partition(low, high);
        quick_sort_internal(low, pi - 1);
        quick_sort_internal(pi + 1, high);
    }
}

template <typename T, typename SizeType>
void quick_sort(T* arr, SizeType size) {
    if (size > 0) {
        quick_sort_internal(arr, arr + (size_t)size - 1);
    }
}

void Sort(int* arr, int size) {
    quick_sort(arr, size);
}