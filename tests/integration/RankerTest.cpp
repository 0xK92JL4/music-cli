#include "core/MusicError.h"
#include "db/Database.h"
#include "db/SongRepository.h"
#include "library/Library.h"
#include "services/Ranker.h"

#include <doctest/doctest.h>

#include <filesystem>

#include "support/TempDir.h"

TEST_SUITE("Ranker integration")
{
    TEST_CASE("setRank moves the file and updates the database")
    {
        TestSupport::TempDir tempDir;
        const auto root = tempDir.path() / "music";
        TestSupport::writeFile(root / "A" / "song.mp3");

        Database database((tempDir.path() / "library.sqlite3").string());
        SongRepository songs(database);
        const int id = songs.insert("song.mp3", Rank::A);
        Library library(root.string());
        Ranker ranker(library, songs);
        const Song song = *songs.findById(id);

        ranker.setRank(song, Rank::S);

        CHECK_FALSE(std::filesystem::exists(root / "A" / "song.mp3"));
        CHECK(std::filesystem::is_regular_file(root / "S" / "song.mp3"));
        REQUIRE(songs.findById(id).has_value());
        CHECK(songs.findById(id)->rank == Rank::S);
    }

    TEST_CASE("setRank is a no-op when the requested rank is unchanged")
    {
        TestSupport::TempDir tempDir;
        const auto root = tempDir.path() / "music";
        TestSupport::writeFile(root / "B" / "song.mp3");

        Database database((tempDir.path() / "library.sqlite3").string());
        SongRepository songs(database);
        const int id = songs.insert("song.mp3", Rank::B);
        Library library(root.string());
        Ranker ranker(library, songs);
        const Song song = *songs.findById(id);

        CHECK_NOTHROW(ranker.setRank(song, Rank::B));
        CHECK(std::filesystem::is_regular_file(root / "B" / "song.mp3"));
        CHECK_FALSE(std::filesystem::exists(root / "A" / "song.mp3"));
    }

    TEST_CASE("setRank moves the file back when the database update fails")
    {
        TestSupport::TempDir tempDir;
        const auto root = tempDir.path() / "music";
        TestSupport::writeFile(root / "A" / "song.mp3");

        Database database((tempDir.path() / "library.sqlite3").string());
        SongRepository songs(database);
        Library library(root.string());
        Ranker ranker(library, songs);
        const Song missingDatabaseSong{999, "song.mp3", Rank::A, std::nullopt};

        CHECK_THROWS_AS(ranker.setRank(missingDatabaseSong, Rank::S), MusicError);
        CHECK(std::filesystem::is_regular_file(root / "A" / "song.mp3"));
        CHECK_FALSE(std::filesystem::exists(root / "S" / "song.mp3"));
    }
}
