#pragma once

#include <algorithm>
#include <tuple>

namespace stdx::details {

template<int N>
struct fixed_string {
    constexpr fixed_string(const char (&str)[N]) { std::copy(str, str + N, data); }
    template <int M>
    constexpr fixed_string(const char (&str)[M]) requires (M <= N) { std::copy(str, str + sizeof(str), data); }
    constexpr fixed_string(char *begin, char *end) { std::copy(begin, end, data); }
    char data[N];
};

struct parse_error : fixed_string<256> {
};

// Шаблонный класс для хранения результатов парсинга

template <typename... Ts>
struct scan_result {
    std::tuple<Ts...> values() {
        return data_;
    }
  private:
    std::tuple<Ts...> data_;
};

} // namespace stdx::details
