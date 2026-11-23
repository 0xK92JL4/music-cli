#include "core/MusicError.h"
#include "db/Database.h"
#include "db/SongRepository.h"

#include <doctest/doctest.h>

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
}
