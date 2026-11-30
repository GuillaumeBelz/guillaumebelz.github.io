#include <array>
#include <cassert>
#include <cstddef>
#include <mdspan>

int main()
{
    std::array<int, 6> storage{};
    using MatrixView = std::mdspan<int, std::extents<std::size_t, 2, 3>>;
    MatrixView matrix{storage.data()};

    matrix[1, 2] = 42;
    assert(storage[5] == 42);
}
