#include "db/Database.h"
#include "db/SongRepository.h"
#include "library/Library.h"
#include "services/Scanner.h"

#include <doctest/doctest.h>

#include <filesystem>

#include "support/TempDir.h"

TEST_SUITE("Scanner integration")
{
    TEST_CASE("diff identifies new library files and database entries without files")
    {
        TestSupport::TempDir tempDir;
        const auto root = tempDir.path() / "music";
        TestSupport::writeFile(root / "A" / "new.mp3");
        TestSupport::writeFile(root / "S" / "kept.mp3");

        Database database((tempDir.path() / "library.sqlite3").string());
        SongRepository songs(database);
        songs.insert("kept.mp3", Rank::S);
        songs.insert("removed.mp3", Rank::B);
        Library library(root.string());
        Scanner scanner(database, songs, library);

        const ScanDiff diff = scanner.diff();

        REQUIRE(diff.added.size() == 1);
        CHECK(diff.added[0].name == "new.mp3");
        CHECK(diff.added[0].rank == Rank::A);
        REQUIRE(diff.removed.size() == 1);
        CHECK(diff.removed[0].name == "removed.mp3");
        CHECK_FALSE(diff.empty());
    }

    TEST_CASE("apply updates the database and a second diff is empty")
    {
        TestSupport::TempDir tempDir;
        const auto root = tempDir.path() / "music";
        TestSupport::writeFile(root / "A" / "new.mp3");

        Database database((tempDir.path() / "library.sqlite3").string());
        SongRepository songs(database);
        const int staleId = songs.insert("stale.mp3", Rank::C);
        Library library(root.string());
        Scanner scanner(database, songs, library);

        const ScanDiff diff = scanner.diff();
        scanner.apply(diff);

        CHECK_FALSE(songs.findById(staleId).has_value());
        REQUIRE(songs.findByName("new.mp3").has_value());
        CHECK(songs.findByName("new.mp3")->rank == Rank::A);
        CHECK(scanner.diff().empty());
    }

    TEST_CASE("apply rolls back database changes when an insert fails")
    {
        TestSupport::TempDir tempDir;
        const auto root = tempDir.path() / "music";
        std::filesystem::create_directories(root);

        Database database((tempDir.path() / "library.sqlite3").string());
        SongRepository songs(database);
        const int removedId = songs.insert("to-remove.mp3", Rank::A);
        songs.insert("already-present.mp3", Rank::B);
        Library library(root.string());
        Scanner scanner(database, songs, library);
        ScanDiff invalidDiff;
        invalidDiff.removed.push_back({removedId, "to-remove.mp3", Rank::A, std::nullopt});
        invalidDiff.added.push_back({"already-present.mp3", Rank::B});

        CHECK_THROWS(scanner.apply(invalidDiff));
        CHECK(songs.findById(removedId).has_value());
        CHECK(songs.findByName("already-present.mp3").has_value());
    }
}
