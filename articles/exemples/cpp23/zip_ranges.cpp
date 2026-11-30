#include <array>
#include <cassert>
#include <ranges>

int main()
{
    const std::array<int, 3> left{1, 2, 3};
    const std::array<int, 2> right{4, 5};

    int dot_product{};
    for (const auto [lhs, rhs] : std::views::zip(left, right))
    {
        dot_product += lhs * rhs;
    }

    assert(dot_product == 14);
}
