#include "app/Args.h"
#include "core/MusicError.h"

#include <doctest/doctest.h>

#include <string>
#include <vector>

namespace
{
    Args makeArgs(std::vector<std::string> tokens)
    {
        std::vector<char *> argv;
        argv.reserve(tokens.size());

        for (std::string &token : tokens)
        {
            argv.push_back(token.data());
        }
        return Args(static_cast<int>(argv.size()), argv.data());
    }
}

TEST_SUITE("Args")
{
    TEST_CASE("parses a command, positionals and flags")
    {
        Args args = makeArgs({"music-cli", "get", "Yesterday", "The Beatles", "--id-only"});

        CHECK(args.command() == "get");
        REQUIRE(args.positionalCount() == 2);
        CHECK(args.positional(0) == "Yesterday");
        CHECK(args.positional(1) == "The Beatles");
        CHECK(args.hasFlag("--id-only"));
        CHECK_FALSE(args.hasFlag("--quiet"));
    }

    TEST_CASE("accepts a command without arguments")
    {
        Args args = makeArgs({"music-cli", "check"});

        CHECK(args.command() == "check");
        CHECK(args.positionalCount() == 0);
        CHECK(args.flags().empty());
    }

    TEST_CASE("handles no command and no arguments")
    {
        Args args = makeArgs({"music-cli"});

        CHECK(args.command().empty());
        CHECK(args.positionalCount() == 0);
        CHECK(args.flags().empty());
    }

    TEST_CASE("stores repeated flags once")
    {
        Args args = makeArgs({"music-cli", "get", "song", "--quiet", "--quiet"});

        CHECK(args.hasFlag("--quiet"));
        CHECK(args.flags().size() == 1);
    }

    TEST_CASE("preserves long options with values as a single flag token")
    {
        Args args = makeArgs({"music-cli", "get", "song", "--limit=5"});

        CHECK(args.hasFlag("--limit=5"));
        CHECK_FALSE(args.hasFlag("--limit"));
    }

    TEST_CASE("treats single-dash tokens as positional arguments")
    {
        Args args = makeArgs({"music-cli", "get", "-x"});

        REQUIRE(args.positionalCount() == 1);
        CHECK(args.positional(0) == "-x");
        CHECK(args.flags().empty());
    }

    TEST_CASE("throws when requesting a missing positional argument")
    {
        Args args = makeArgs({"music-cli", "get", "song"});

        CHECK_THROWS_AS(args.positional(1), MusicError);
        CHECK_THROWS_AS(args.positional(100), MusicError);
    }
}
