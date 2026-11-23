#include "core/MusicError.h"
#include "core/Parse.h"

#include <doctest/doctest.h>

#include <limits>
#include <string>

TEST_SUITE("Parse")
{
    TEST_CASE("integer parses ordinary signed decimal values")
    {
        CHECK(Parse::integer("0", "id") == 0);
        CHECK(Parse::integer("42", "id") == 42);
        CHECK(Parse::integer("-17", "score") == -17);
    }

    TEST_CASE("integer accepts the exact int boundaries")
    {
        CHECK(Parse::integer(std::to_string(std::numeric_limits<int>::min()), "value") ==
              std::numeric_limits<int>::min());
        CHECK(Parse::integer(std::to_string(std::numeric_limits<int>::max()), "value") ==
              std::numeric_limits<int>::max());
    }

    TEST_CASE("integer accepts leading zeroes and negative zero")
    {
        CHECK(Parse::integer("00042", "id") == 42);
        CHECK(Parse::integer("-0", "id") == 0);
        CHECK(Parse::integer("-000", "id") == 0);
    }

    TEST_CASE("integer rejects empty, malformed and partially numeric input")
    {
        CHECK_THROWS_AS(Parse::integer("", "id"), MusicError);
        CHECK_THROWS_AS(Parse::integer("abc", "id"), MusicError);
        CHECK_THROWS_AS(Parse::integer("12abc", "id"), MusicError);
        CHECK_THROWS_AS(Parse::integer(" 12", "id"), MusicError);
        CHECK_THROWS_AS(Parse::integer("12 ", "id"), MusicError);
        CHECK_THROWS_AS(Parse::integer("+12", "id"), MusicError);
        CHECK_THROWS_AS(Parse::integer("--1", "id"), MusicError);
        CHECK_THROWS_AS(Parse::integer("-", "id"), MusicError);
    }

    TEST_CASE("integer reports values immediately outside the int range")
    {
        const long long above = static_cast<long long>(std::numeric_limits<int>::max()) + 1;
        const long long below = static_cast<long long>(std::numeric_limits<int>::min()) - 1;

        CHECK_THROWS_AS(Parse::integer(std::to_string(above), "id"), MusicError);
        CHECK_THROWS_AS(Parse::integer(std::to_string(below), "id"), MusicError);
    }

    TEST_CASE("integer rejects embedded NUL bytes and trailing data")
    {
        const std::string embeddedNul("12\0", 3);

        CHECK_THROWS_AS(Parse::integer(embeddedNul, "id"), MusicError);
        CHECK_THROWS_AS(Parse::integer("12.0", "score"), MusicError);
    }
}
