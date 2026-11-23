#include "ui/Text.h"

#include <doctest/doctest.h>

TEST_SUITE("Text")
{
    TEST_CASE("width counts ASCII characters as terminal columns")
    {
        CHECK(Text::width("music-cli") == 9);
        CHECK(Text::width("") == 0);
    }

    TEST_CASE("width counts UTF-8 characters according to terminal columns")
    {
        Text::initLocale();

        CHECK(Text::width("\xC3\xA9") == 1);       // é
        CHECK(Text::width("\xE7\x95\x8C") == 2); // 界
        CHECK(Text::width("A\xC3\xA9\xE7\x95\x8C") == 4);
    }
}
