/**
 * @file    O_open_source.cpp
 * @brief   A high-performance output tool designed for daily coding practice.
 *          Features automatic container support, type deduction, and formatting.
 *
 * @author  xuanyu
 * @date    Created: 2025-12-02
 * @version 1.0.0
 *
 * Lowest C++ standard required: C++17
 */
#include <cstdio>
#include <type_traits>
#include <string_view>
#include <cmath>
#include <climits>
#include <string>
#include <array>
#include <deque>
#include <vector>
#include <utility>
namespace O {
    namespace traits {
        template<typename T> struct is_iterable_container : std::false_type {};
        template<typename T> struct is_iterable_container<std::vector<T>> : std::true_type {};
        template<typename T> struct is_iterable_container<std::deque<T>> : std::true_type {};
        template<typename T, size_t N> struct is_iterable_container<std::array<T, N>> : std::true_type {};
        template<typename T> inline constexpr bool is_iterable_container_v = is_iterable_container<T>::value;

        template<typename T> struct is_pair : std::false_type {};
        template<typename T1, typename T2> struct is_pair<std::pair<T1, T2>> : std::true_type {};
        template<typename T> inline constexpr bool is_pair_v = is_pair<T>::value;
    }
    // Basic tools to construct fast output.
    namespace tool {
        void qp_c(const char c) noexcept {
        #if defined(_WIN64)
            _putchar_nolock(c);
        #elif defined(__linux__)
            putchar_unlocked(c);
        #else
            putchar(c);
        #endif
        }
        void qp_s(const char* sta)    noexcept {while (*sta) qp_c(*sta++);}
        void qp_s_r(const char* end)  noexcept {while (*end) qp_c(*end--);}  // Unsafe, don't use it in your codes.
        void qp_sv(const std::string_view s) noexcept {for (const auto c: s) {qp_c(c);}}

        char int_to_char(const long long c)  noexcept {
            return static_cast<char>(c + '0');
        }
        void qp_int(long long i)      noexcept {
            if (i == LLONG_MIN) {qp_s("-9223372036854775808"/* -2 << 64 */); return;}
            if (i < 0)  {qp_c('-'); i = -i;}
            std::array<char, 32> buf{}; int ind = 0;
            buf[ind++] = '\0';
            do {buf[ind++] = int_to_char(i % 10); i /= 10;} while (i > 0);
            qp_s_r(buf.data() + ind - 1);
        }

        // format output for float
        // precision [0, 6] only
        // guarantee single-digit accuracy
        inline int float_precision = 6;
        constexpr long long POW10_TABLE_LL[] = {1, 10, 100, 1000, 10000, 100000, 1000000};
        constexpr double POW10_TABLE_D[] = {1.0, 10.0, 100.0, 1000.0, 10000.0, 100000.0, 1000000.0};
        void qp_float_format(double f, int k = float_precision) {
            if (k < 0 || k > 6) {qp_s("\nERROR: O::tool::qp_float_format(): k OUT_OF_RANGE [0, 6]\n"); return;}
            if (std::isnan(f)) {qp_s("NaN"); return;} if (std::isinf(f)) {qp_s("INF"); return;}
            if (f < 0) {qp_c('-'); f = -f;}
            const long long ll_scale = POW10_TABLE_LL[k]; const double d_scale = POW10_TABLE_D[k];
            const double p = f * d_scale;
            if (p > 9007199254740992.0/* 2 << 53 */) {qp_s("\nERROR: O::tool::qp_float_format(): num TOO LARGE\n"); return;}
            const long long scaled = llround(p);
            const long long ip = scaled / ll_scale; const long long fp = scaled % ll_scale;
            qp_int(ip); if (k ==  0) return; qp_c('.');
            if (fp == 0) {while (k--) qp_c('0'); return;}
            long long t = fp * 10; while (t < ll_scale) {qp_c('0'); t *= 10;}
            qp_int(fp);
        }
    }
    namespace detail {
        inline bool Char_space = true; inline bool Num_space = true;
        void print_val(const char c) noexcept {tool::qp_c(c); if (Char_space && c != '\n') tool::qp_c(' ');}

        template<typename T>
        void print_val(T&& val) {
            using base_type = std::remove_cv_t<std::remove_reference_t<T>>;
            if constexpr (traits::is_iterable_container_v<base_type>) {
                for (auto&& e: val)
                    print_val(e);
                tool::qp_c('\n');
            }
            else if constexpr (traits::is_pair_v<base_type>) {
                print_val(val.first); print_val(val.second);
            }
            else
                if constexpr (std::is_constructible_v<std::string_view, base_type>) {
                    const auto s = static_cast<std::string_view>(val);
                    tool::qp_sv(s); if (Char_space) tool::qp_c(' ');
                }
                else if constexpr  (std::is_integral_v<base_type>) {
                    const auto i = static_cast<long long>(val);
                    tool::qp_int(i); if (Num_space) tool::qp_c(' ');
                }
                else if constexpr (std::is_floating_point_v<base_type>) {
                    const auto d = static_cast<double>(val);
                    tool::qp_float_format(d, tool::float_precision); if (Num_space) tool::qp_c(' ');
                }
                else
                    tool::qp_s("\nERROR: O::detail::print(): UNEXPECTED TYPENAME");
        }
    }
    // interface
    static void set_float_precision(const int k) {
        if (k < 0 || k > 6)
            {tool::qp_s("\nERROR: O::set_float_precision(): k OUT_OF_RANGE [0, 6]\n"); return;}
        tool::float_precision = k;
    }
    static void set_separator(const bool chars_set = true, const bool num_set = true) {
        detail::Char_space = chars_set;
        detail::Num_space = num_set;
    }

    static void print() {}
    template<typename T>
    static void print(T&& val) {
        detail::print_val(std::forward<T>(val));
    }
    template<typename T, typename... Args>
    static void print(T&& val, Args&&... args) {
        detail::print_val(std::forward<T>(val));
        print(std::forward<Args>(args)...);
    }

    static void println() {tool::qp_c('\n');}
    template<typename T>
    static void println(T&& val) {
        print(std::forward<T>(val));
        tool::qp_c('\n');
    }
    template<typename T, typename... Args>
    static void println(T&& val, Args&&... args) {
        print(std::forward<T>(val), std::forward<Args>(args)...);
        tool::qp_c('\n');
    }
}
int main() {
    // Import the custom output namespace
    using namespace O;

    // --- 1. Basic Output ---
    // print() supports variadic templates (multiple arguments of different types).
    println("=== 1. Basic Output ===");
    print("Hello, World!");
    println(); // Print a newline

    // Mixed types: C-style string, integer, char, and double.
    println("Mixed types:", 47, 'x', 2.71828);


    // --- 2. Floating Point Precision ---
    // Default precision is usually 6 digits.
    println("\n=== 2. Floating Point Precision ===");
    const double pi = 3.14159265358979323846;

    print("Default precision (6): ", pi, '\n');

    // Change precision to 2 decimal places.
    set_float_precision(2);
    print("Set precision to 2:    ", pi, '\n');

    // Reset precision to default (or another value like 4).
    set_float_precision(4);
    println("Set precision to 4:    ", pi);


    // --- 3. Container Support ---
    // The tool automatically iterates over standard containers (vector, deque, array).
    println("\n=== 3. Container Support ===");

    std::vector<int> v = {1, 1, 2, 3, 5};
    println(v); // Automatically prints elements separated by spaces

    // Nested containers (2D Vector) support.
    std::vector<std::vector<std::string>> vv = {
        {"I", "am"},
        {"a", "matrix"}
    };
    print(vv);
    // 3D, 4D...

    // --- 4. Pairs ---
    // std::pair is supported directly.
    println("=== 4. Pairs ===");
    std::pair<int, std::string> what_I_have = {1, "Apple"};
    print(what_I_have, '\n');


    // --- 5. Formatting Control (Separators) ---
    // By default, spaces are added between elements. You can disable this.
    println("\n=== 5. Formatting Control ===");

    println("G", "o", "o", "d");

    set_separator(false); // Disable spaces
    println("B", "y", "e", ".");

    // Restore default settings
    set_separator(true);
    println();
    print("You,", "got", "it!");

    return 0;
}