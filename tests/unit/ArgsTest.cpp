#include "app/Args.h"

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
}
