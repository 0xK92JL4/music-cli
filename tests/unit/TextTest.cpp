#include "ui/Text.h"

#include <doctest/doctest.h>

TEST_SUITE("Text")
{
    TEST_CASE("width counts ASCII characters as terminal columns")
    {
        Text::initLocale();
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

    TEST_CASE("width ignores terminal control characters")
    {
        Text::initLocale();

        CHECK(Text::width("a\tb\nc\rd") == 4);
        CHECK(Text::width("\x1B[31m") == 4);
    }

    TEST_CASE("width handles combining accents as zero-width marks")
    {
        Text::initLocale();

        CHECK(Text::width("e\xCC\x81") == 1); // e + combining acute accent
    }

    TEST_CASE("width does not read past truncated or malformed UTF-8")
    {
        Text::initLocale();
        const std::string truncated("\xE2\x82", 2);
        const std::string invalidLead("\xFF", 1);
        const std::string badContinuation("\xE2x", 2);

        CHECK(Text::width(truncated) >= 1);
        CHECK(Text::width(invalidLead) >= 1);
        CHECK(Text::width(badContinuation) >= 1);
    }
}
