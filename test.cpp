#include "pch.h"
#include <cstring>
#include <algorithm>
#include <iostream>

int strlenn(char* str) {
    if (!str) return 0;
    int length = 0;
    while (*str != '\0') { length++; str++; }
    return length;
}

char* get_str(char* destination, char* source) {
    if (!destination || !source) return nullptr;
    char* start = destination;
    while (*source != '\0') { *destination = *source; destination++; source++; }
    *destination = '\0';
    return start;
}

int strcmpp(char* str1, char* str2) {
    if (!str1 || !str2) return 0;
    while (*str1 && (*str1 == *str2)) { str1++; str2++; }
    return *(unsigned char*)str1 - *(unsigned char*)str2;
}

bool is_string_valid(char* str) {
    if (str == nullptr) return false;
    if (*str == '\0') return false;

    char* p = str;
    while (*p != '\0') {
        if (*p == ',' && *(p + 1) == ';') {
            return false;
        }
        if (*p == ',' && *(p + 1) == ',') {
            return false;
        }
        p++;
    }
    return true;
}

template <typename T>
void swap(T* a, T* b) {
    T t = *a;
    *a = *b;
    *b = t;
}

template <typename T>
bool is_less_or_equal(T a, T b) { return a <= b; }

template <>
bool is_less_or_equal<char*>(char* a, char* b) {
    return std::strcmp(a, b) <= 0;
}

template <typename T>
T* partition(T* low, T* high) {
    T pivot = *high;
    T* i = low - 1;
    for (T* j = low; j <= high - 1; j++) {
        if (is_less_or_equal(*j, pivot)) {
            i++;
            swap(i, j);
        }
    }
    swap(i + 1, high);
    return i + 1;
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

TEST(QuickSortTest, SortsArrayInAscendingOrder)
{
    char* arr[] = { "banana", "apple", "cherry", "date", "elderberry" };
    size_t length = sizeof(arr) / sizeof(arr[0]);

    quick_sort(arr, length);

    for (size_t i = 1; i < length; i++)
    {
        ASSERT_TRUE(strcmp(arr[i - 1], arr[i]) <= 0);
    }
}

TEST(QuickSortTest, SingleElementArray) {
    char* arr[] = { "hello" };
    quick_sort(arr, 1);
    ASSERT_STREQ(arr[0], "hello");
}

TEST(QuickSortTest, SortedArray) {
    char* arr[] = { "alpha", "beta", "gamma" };
    quick_sort(arr, 3);
    ASSERT_STREQ(arr[0], "alpha");
    ASSERT_STREQ(arr[1], "beta");
    ASSERT_STREQ(arr[2], "gamma");
}

TEST(QuickSortTest, ReverseSortedArray) {
    char* arr[] = { "gamma", "beta", "alpha" };
    quick_sort(arr, 3);
    ASSERT_STREQ(arr[0], "alpha");
    ASSERT_STREQ(arr[1], "beta");
    ASSERT_STREQ(arr[2], "gamma");
}

TEST(QuickSortTest, RandomArray) {
    char* arr[] = { "hello", "world", "foo", "bar", "baz", "qux", "quux", "corge" };
    quick_sort(arr, 8);
    ASSERT_STREQ(arr[0], "bar");
    ASSERT_STREQ(arr[1], "baz");
    ASSERT_STREQ(arr[2], "corge");
    ASSERT_STREQ(arr[3], "foo");
    ASSERT_STREQ(arr[4], "hello");
    ASSERT_STREQ(arr[5], "quux");
    ASSERT_STREQ(arr[6], "qux");
    ASSERT_STREQ(arr[7], "world");
}

TEST(StringProcessorTest, ValidString_ReturnsTrue)
{
    char str[] = "Valid string: apple, banana; cherry";
    bool isValid = is_string_valid(str);
    EXPECT_TRUE(isValid);
}

TEST(StringProcessorTest, InvalidString_ReturnsFalse)
{
    char str[] = "Invalid string: apple,; banana; cherry";
    bool isValid = is_string_valid(str);
    EXPECT_FALSE(isValid);
}

TEST(SwapTest, SwapsValuesCorrectly)
{
    char* a = "apple";
    char* b = "banana";

    swap(&a, &b);

    EXPECT_STREQ(a, "banana");
    EXPECT_STREQ(b, "apple");
}