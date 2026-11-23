// These tests describe desired behavior for defects already identified in the
// review. Their names start with '.', so doctest hides them from the default
// suite until the corresponding production fixes are implemented.
// Run one explicitly with:
//   make test TEST_ARGS='--test-case=".global flags before the command*"'

#include "app/Args.h"
#include "core/Song.h"
#include "db/Database.h"
#include "core/MusicError.h"
#include "services/Matcher.h"

#include <doctest/doctest.h>

#include "support/TempDir.h"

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

TEST_SUITE("Known issues")
{
    TEST_CASE(".global flags before the command must not hide the command")
    {
        Args args = makeArgs({"music-cli", "--quiet", "check"});

        CHECK(args.command() == "check");
        CHECK(args.hasFlag("--quiet"));
    }

    TEST_CASE(".one-character unrelated fuzzy queries must not match")
    {
        const Song song{1, "Yesterday.mp3", Rank::A, std::nullopt};

        CHECK_FALSE(Matcher::isClose(song, "x"));
    }

    TEST_CASE(".matching should case-fold non-Latin scripts")
    {
        const Song song{1, "МОСКВА.mp3", Rank::A, std::nullopt};

        CHECK(Matcher::isClose(song, "москва"));
    }

    TEST_CASE(".database should reject rank values outside the rank enum")
    {
        TestSupport::TempDir tempDir;
        Database database((tempDir.path() / "library.sqlite3").string());

        CHECK_THROWS_AS(
            database.exec("INSERT INTO songs (name, rank) VALUES ('invalid.mp3', 'D')"),
            MusicError);
    }
}
