#pragma once

int strlenn(char* str) {
    if (!str) return 0;
    int length = 0;
    while (*str != '\0') {
        length++;
        str++;
    }
    return length;
}

char* get_str(char* destination, char* source) {
    if (!destination || !source) return nullptr;
    char* start = destination;
    while (*source != '\0') {
        *destination = *source;
        destination++;
        source++;
    }
    *destination = '\0';
    return start;
}

int strcmpp(char* str1, char* str2) {
    if (!str1 || !str2) return 0;
    while (*str1 && (*str1 == *str2)) {
        str1++;
        str2++;
    }
    return *(unsigned char*)str1 - *(unsigned char*)str2;
}

bool is_string_valid(char* str) {
    if (str == nullptr) return false;
    if (*str == '\0') return false;

    char* p = str;
    while (*p != '\0') {
        if (*p == ',' && *(p + 1) == ',') {
            return false;
        }
        p++;
    }
    return true;
}