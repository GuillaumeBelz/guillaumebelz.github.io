#include <array>
#include <cassert>
#include <cstddef>
#include <utility>

constexpr bool evaluated_at_compile_time()
{
    if consteval
    {
        return true;
    }
    else
    {
        return false;
    }
}

class Matrix2x2
{
public:
    constexpr int& operator[](std::size_t row, std::size_t column) noexcept
    {
        return values_[row * 2 + column];
    }

    constexpr int operator[](std::size_t row, std::size_t column) const noexcept
    {
        return values_[row * 2 + column];
    }

private:
    std::array<int, 4> values_{};
};

enum class Permission : unsigned char
{
    read = 1,
    write = 2
};

int main()
{
    static_assert(evaluated_at_compile_time());
    assert(!evaluated_at_compile_time());

    Matrix2x2 matrix;
    matrix[1, 0] = 42;
    assert((matrix[1, 0] == 42));

    constexpr auto write_value = std::to_underlying(Permission::write);
    static_assert(write_value == 2);
}
