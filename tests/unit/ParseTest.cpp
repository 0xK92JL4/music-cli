#include "core/MusicError.h"
#include "core/Parse.h"

#include <doctest/doctest.h>

TEST_SUITE("Parse")
{
    TEST_CASE("integer parses ordinary signed decimal values")
    {
        CHECK(Parse::integer("0", "id") == 0);
        CHECK(Parse::integer("42", "id") == 42);
        CHECK(Parse::integer("-17", "score") == -17);
    }

    TEST_CASE("integer rejects empty, malformed and partially numeric input")
    {
        CHECK_THROWS_AS(Parse::integer("", "id"), MusicError);
        CHECK_THROWS_AS(Parse::integer("abc", "id"), MusicError);
        CHECK_THROWS_AS(Parse::integer("12abc", "id"), MusicError);
        CHECK_THROWS_AS(Parse::integer(" 12", "id"), MusicError);
    }

    TEST_CASE("integer reports values outside the int range")
    {
        CHECK_THROWS_AS(Parse::integer("999999999999999999999", "id"), MusicError);
        CHECK_THROWS_AS(Parse::integer("-999999999999999999999", "id"), MusicError);
    }
}
