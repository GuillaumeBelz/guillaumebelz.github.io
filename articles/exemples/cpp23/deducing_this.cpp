#include <cassert>

constexpr auto factorial = [](this auto&& self, unsigned int value) -> unsigned long long
{
    return value < 2 ? 1ULL : value * self(value - 1);
};

int main()
{
    static_assert(factorial(5) == 120);
    assert(factorial(6) == 720);
}
