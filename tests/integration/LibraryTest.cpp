#include "core/MusicError.h"
#include "library/Library.h"

#include <doctest/doctest.h>

#include <filesystem>
#include <fstream>
#include <string>

#include "support/TempDir.h"

TEST_SUITE("Library integration")
{
    TEST_CASE("list returns MP3 files and reports other entries")
    {
        TestSupport::TempDir tempDir;
        const std::filesystem::path rankDirectory = tempDir.path() / "A";
        std::filesystem::create_directories(rankDirectory);
        std::ofstream(rankDirectory / "song.mp3").put('x');
        std::ofstream(rankDirectory / "notes.txt").put('x');

        const Library library(tempDir.path().string());
        const LibraryListing listing = library.list();

        REQUIRE(listing.songs.size() == 1);
        CHECK(listing.songs[0].name == "song.mp3");
        CHECK(listing.songs[0].rank == Rank::A);
        REQUIRE(listing.warnings.size() == 1);
        CHECK(listing.warnings[0].find("notes.txt") != std::string::npos);
    }

    TEST_CASE("move relocates a song between rank directories")
    {
        TestSupport::TempDir tempDir;
        const std::filesystem::path sourceDirectory = tempDir.path() / "A";
        std::filesystem::create_directories(sourceDirectory);
        std::ofstream(sourceDirectory / "song.mp3").put('x');

        Library library(tempDir.path().string());
        library.move("song.mp3", Rank::A, Rank::S);

        CHECK_FALSE(std::filesystem::exists(sourceDirectory / "song.mp3"));
        CHECK(std::filesystem::is_regular_file(tempDir.path() / "S" / "song.mp3"));
    }

    TEST_CASE("list rejects a missing library root")
    {
        TestSupport::TempDir tempDir;
        const std::filesystem::path missingRoot = tempDir.path() / "missing";
        const Library library(missingRoot.string());

        CHECK_THROWS_AS(library.list(), MusicError);
    }
}
