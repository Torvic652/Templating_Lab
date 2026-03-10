#include <iostream>
#include <vector>
#include <functional>
#include <cassert>
#include <algorithm>

using namespace std;

// vec_fill: Fills a 10-element vector with elem, elem + 1, elem + 2, etc.
template <typename T>
vector<T> vec_fill(T elem) {
    vector<T> result(10)
        for (size_t i = 0; i < 10; ++i) {
            result[i] = elem + static_cast<T>(i);
        }
    return result;
}

// until: Applies func to elem repeatedly until predicate(elem) is true.
template <typename T, typename Func, typename Pred>
T until(T elem, Func func, Pred predicate) {
    while (!predicate(elem)) {
        elem = func(elem);
    }
    return elem;
}

// order: Sorts a, b, c such that a >= b >= c.
template <typename T>
void order(T& a, T& b, T& c) {
    if (a < b) std::swap(a, b);
    if (a < c) std::swap(a, c);
    if (b < c) std::swap(b, c);
}

// Test cases
int main() {
    // Test vec_fill
    {
        auto vec_int = vec_fill(5);
        assert(vec_int == std::vector<int>({ 5, 6, 7, 8, 9, 10, 11, 12, 13, 14 }));

        auto vec_double = vec_fill(1.5);
        assert(vec_double == std::vector<double>({ 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, 7.5, 8.5, 9.5, 10.5 }));

        auto vec_char = vec_fill('a');
        assert(vec_char == std::vector<char>({ 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j' }));
    }

    // Test until
    {
        auto result_int = until(1, [](int x) { return x * 2; }, [](int x) { return x >= 16; });
        assert(result_int == 16);

        auto result_double = until(0.5, [](double x) { return x + 0.5; }, [](double x) { return x >= 2.0; });
        assert(result_double == 2.0);

        auto result_char = until('a', [](char c) { return c + 1; }, [](char c) { return c > 'd'; });
        assert(result_char == 'e');
    }

    // Test order
    {
        int a = 3, b = 1, c = 2;
        order(a, b, c);
        assert((a == 3 && b == 2 && c == 1));

        double x = 1.1, y = 3.3, z = 2.2;
        order(x, y, z);
        assert((x == 3.3 && y == 2.2 && z == 1.1));

        char p = 'b', q = 'a', r = 'c';
        order(p, q, r);
        assert((p == 'c' && q == 'b' && r == 'a'));
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}