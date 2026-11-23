#include "db/Database.h"
#include "db/SongRepository.h"
#include "library/Library.h"
#include "services/Organizer.h"

#include <doctest/doctest.h>

#include <string>

#include "support/TempDir.h"

TEST_SUITE("Organizer integration")
{
    TEST_CASE("plan finds misplaced files and skips duplicates")
    {
        TestSupport::TempDir tempDir;
        const auto root = tempDir.path() / "music";
        TestSupport::writeFile(root / "A" / "move.mp3");
        TestSupport::writeFile(root / "A" / "duplicate.mp3");
        TestSupport::writeFile(root / "S" / "duplicate.mp3");

        Database database((tempDir.path() / "library.sqlite3").string());
        SongRepository songs(database);
        songs.insert("move.mp3", Rank::S);
        songs.insert("duplicate.mp3", Rank::A);
        songs.insert("missing.mp3", Rank::B);
        Library library(root.string());
        Organizer organizer(library, songs);

        const OrganizePlan plan = organizer.plan();

        REQUIRE(plan.moves.size() == 1);
        CHECK(plan.moves[0].name == "move.mp3");
        CHECK(plan.moves[0].from == Rank::A);
        CHECK(plan.moves[0].to == Rank::S);
        REQUIRE(plan.skipped.size() == 1);
        CHECK(plan.skipped[0].find("duplicate.mp3") != std::string::npos);
    }

    TEST_CASE("apply moves planned files and reports individual failures")
    {
        TestSupport::TempDir tempDir;
        const auto root = tempDir.path() / "music";
        TestSupport::writeFile(root / "A" / "move.mp3");

        Database database((tempDir.path() / "library.sqlite3").string());
        SongRepository songs(database);
        Library library(root.string());
        Organizer organizer(library, songs);
        OrganizePlan plan;
        plan.moves.push_back({"move.mp3", Rank::A, Rank::S});
        plan.moves.push_back({"missing.mp3", Rank::A, Rank::B});

        const OrganizeResult result = organizer.apply(plan);

        REQUIRE(result.moved.size() == 1);
        CHECK(result.moved[0].name == "move.mp3");
        REQUIRE(result.failed.size() == 1);
        CHECK(std::filesystem::is_regular_file(root / "S" / "move.mp3"));
    }
}
