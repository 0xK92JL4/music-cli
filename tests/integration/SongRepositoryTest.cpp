#include "core/MusicError.h"
#include "db/Database.h"
#include "db/SongRepository.h"

#include <doctest/doctest.h>

#include <limits>
#include <string>

#include "support/TempDir.h"

TEST_SUITE("SongRepository integration")
{
    TEST_CASE("supports inserting, finding, updating and removing songs")
    {
        TestSupport::TempDir tempDir;
        Database database((tempDir.path() / "library.sqlite3").string());
        SongRepository songs(database);

        const int id = songs.insert("song.mp3", Rank::A);
        CHECK(id == 1);

        const auto inserted = songs.findById(id);
        REQUIRE(inserted.has_value());
        CHECK(inserted->name == "song.mp3");
        CHECK(inserted->rank == Rank::A);
        CHECK_FALSE(inserted->score.has_value());

        songs.updateRank(id, Rank::S);
        songs.updateScore(id, 9);

        const auto updated = songs.findByName("song.mp3");
        REQUIRE(updated.has_value());
        CHECK(updated->rank == Rank::S);
        CHECK(updated->score == 9);

        songs.remove(id);
        CHECK_FALSE(songs.findById(id).has_value());
    }

    TEST_CASE("returns empty results for unknown songs")
    {
        TestSupport::TempDir tempDir;
        Database database((tempDir.path() / "library.sqlite3").string());
        const SongRepository songs(database);

        CHECK_FALSE(songs.findById(404).has_value());
        CHECK_FALSE(songs.findById(0).has_value());
        CHECK_FALSE(songs.findById(-1).has_value());
        CHECK_FALSE(songs.findByName("missing.mp3").has_value());
        CHECK(songs.all().empty());
    }

    TEST_CASE("rejects duplicate song names")
    {
        TestSupport::TempDir tempDir;
        Database database((tempDir.path() / "library.sqlite3").string());
        SongRepository songs(database);

        songs.insert("song.mp3", Rank::A);
        CHECK_THROWS_AS(songs.insert("song.mp3", Rank::B), MusicError);
    }

    TEST_CASE("binds names containing quotes and SQL-like text as data")
    {
        TestSupport::TempDir tempDir;
        Database database((tempDir.path() / "library.sqlite3").string());
        SongRepository songs(database);
        const std::string name = "O'Connor; DROP TABLE songs; --.mp3";

        const int id = songs.insert(name, Rank::B);
        const auto found = songs.findById(id);

        REQUIRE(found.has_value());
        CHECK(found->name == name);
        CHECK(songs.all().size() == 1);
    }

    TEST_CASE("preserves scores at the int boundaries")
    {
        TestSupport::TempDir tempDir;
        Database database((tempDir.path() / "library.sqlite3").string());
        SongRepository songs(database);
        const int id = songs.insert("score.mp3", Rank::C);

        songs.updateScore(id, std::numeric_limits<int>::min());
        REQUIRE(songs.findById(id).has_value());
        CHECK(songs.findById(id)->score == std::numeric_limits<int>::min());

        songs.updateScore(id, std::numeric_limits<int>::max());
        REQUIRE(songs.findById(id).has_value());
        CHECK(songs.findById(id)->score == std::numeric_limits<int>::max());
    }

    TEST_CASE("update and remove reject unknown IDs")
    {
        TestSupport::TempDir tempDir;
        Database database((tempDir.path() / "library.sqlite3").string());
        SongRepository songs(database);

        CHECK_THROWS_AS(songs.updateRank(999, Rank::SS), MusicError);
        CHECK_THROWS_AS(songs.updateScore(999, 10), MusicError);
        CHECK_THROWS_AS(songs.remove(999), MusicError);
    }

    TEST_CASE("all returns songs in ID insertion order")
    {
        TestSupport::TempDir tempDir;
        Database database((tempDir.path() / "library.sqlite3").string());
        SongRepository songs(database);

        const int first = songs.insert("first.mp3", Rank::SS);
        const int second = songs.insert("second.mp3", Rank::S);
        const int third = songs.insert("third.mp3", Rank::A);
        const auto all = songs.all();

        REQUIRE(all.size() == 3);
        CHECK(all[0].id == first);
        CHECK(all[1].id == second);
        CHECK(all[2].id == third);
    }
}
