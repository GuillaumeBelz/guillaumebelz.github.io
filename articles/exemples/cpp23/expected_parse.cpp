#include <cassert>
#include <charconv>
#include <expected>
#include <string_view>
#include <system_error>

enum class ParseError
{
    invalid_integer,
    out_of_range
};

std::expected<int, ParseError> parse_integer(std::string_view text)
{
    int value{};
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);

    if (error == std::errc::result_out_of_range)
    {
        return std::unexpected{ParseError::out_of_range};
    }

    if (error != std::errc{} || end != text.data() + text.size())
    {
        return std::unexpected{ParseError::invalid_integer};
    }

    return value;
}

int main()
{
    const auto valid = parse_integer("42");
    assert(valid && *valid == 42);

    const auto invalid = parse_integer("42x");
    assert(!invalid && invalid.error() == ParseError::invalid_integer);
}
