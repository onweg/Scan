#pragma once

#include <algorithm>

namespace stdx::details {

// Шаблонный класс, хранящий C-style строку фиксированной длины

template<int N>
struct fixed_string {
    constexpr fixed_string(const char (&str)[N]) {
        std::copy(str, str + N, data);
    }
    constexpr fixed_string(const char *(&str)) requires (sizeof(str) <= N) {
        std::copy(str, str + sizeof(str), data);
    }
    constexpr fixed_string(char *begin, char *end) {
        std::copy(begin, end, data);
    }
    char data[N];
};

// Шаблонный класс, хранящий fixed_string достаточной длины для хранения ошибки парсинга

template<>
struct parse_error : fixed_string<256>

{};

// Шаблонный класс для хранения результатов парсинга

template <typename... Ts>
struct scan_result {
// ваш код здесь
// измените реализацию
    int i;
};

} // namespace stdx::details
