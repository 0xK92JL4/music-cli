#include "config/config.h"

#include <cstdlib>
#include <doctest/doctest.h>

TEST_CASE("Config::envOrDefault")
{
    SUBCASE("returns the default when the variable is unset")
    {
        unsetenv("MUSIC_CLI_TEST_VALUE");

        CHECK(Config::envOrDefault(
            "MUSIC_CLI_TEST_VALUE",
            "default"
        ) == "default");
    }

    SUBCASE("returns the environment variable when set")
    {
        setenv("MUSIC_CLI_TEST_VALUE", "custom", 1);

        CHECK(Config::envOrDefault(
            "MUSIC_CLI_TEST_VALUE",
            "default"
        ) == "custom");

        unsetenv("MUSIC_CLI_TEST_VALUE");
    }

    SUBCASE("returns the default when the variable is empty")
    {
        setenv("MUSIC_CLI_TEST_VALUE", "", 1);

        CHECK(Config::envOrDefault(
            "MUSIC_CLI_TEST_VALUE",
            "default"
        ) == "default");

        unsetenv("MUSIC_CLI_TEST_VALUE");
    }
}

TEST_CASE("Config::terminal")
{
    setenv("MUSIC_CLI_TERMINAL", "st -e", 1);

    const std::vector<std::string> command = Config::terminal();

    REQUIRE(command.size() == 2);
    CHECK(command[0] == "st");
    CHECK(command[1] == "-e");

    unsetenv("MUSIC_CLI_TERMINAL");
}
