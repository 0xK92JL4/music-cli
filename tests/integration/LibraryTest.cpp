#include "core/MusicError.h"
#include "library/Library.h"

#include <doctest/doctest.h>

#include <filesystem>
#include <string>

#include "support/TempDir.h"

namespace
{
    namespace fs = std::filesystem;
}

TEST_SUITE("Library integration")
{
    TEST_CASE("list returns MP3 files and reports other entries")
    {
        TestSupport::TempDir tempDir;
        const fs::path rankDirectory = tempDir.path() / "A";
        TestSupport::writeFile(rankDirectory / "song.mp3");
        TestSupport::writeFile(rankDirectory / "notes.txt");

        const Library library(tempDir.path().string());
        const LibraryListing listing = library.list();

        REQUIRE(listing.songs.size() == 1);
        CHECK(listing.songs[0].name == "song.mp3");
        CHECK(listing.songs[0].rank == Rank::A);
        REQUIRE(listing.warnings.size() == 1);
        CHECK(listing.warnings[0].find("notes.txt") != std::string::npos);
    }

    TEST_CASE("list accepts uppercase MP3 extensions")
    {
        TestSupport::TempDir tempDir;
        TestSupport::writeFile(tempDir.path() / "SS" / "song.MP3");

        const Library library(tempDir.path().string());
        const LibraryListing listing = library.list();

        REQUIRE(listing.songs.size() == 1);
        CHECK(listing.songs[0].name == "song.MP3");
        CHECK(listing.songs[0].rank == Rank::SS);
    }

    TEST_CASE("list returns an empty result for an empty library root")
    {
        TestSupport::TempDir tempDir;
        const Library library(tempDir.path().string());
        const LibraryListing listing = library.list();

        CHECK(listing.songs.empty());
        CHECK(listing.warnings.empty());
    }

    TEST_CASE("list rejects a missing or non-directory library root")
    {
        TestSupport::TempDir tempDir;
        const fs::path missingRoot = tempDir.path() / "missing";
        const fs::path fileRoot = tempDir.path() / "not-a-directory";
        TestSupport::writeFile(fileRoot);

        CHECK_THROWS_AS(Library(missingRoot.string()).list(), MusicError);
        CHECK_THROWS_AS(Library(fileRoot.string()).list(), MusicError);
    }

    TEST_CASE("move relocates a song between rank directories")
    {
        TestSupport::TempDir tempDir;
        const fs::path source = tempDir.path() / "A" / "song.mp3";
        TestSupport::writeFile(source, "audio-data");

        Library library(tempDir.path().string());
        library.move("song.mp3", Rank::A, Rank::S);

        CHECK_FALSE(fs::exists(source));
        CHECK(TestSupport::readFile(tempDir.path() / "S" / "song.mp3") == "audio-data");
    }

    TEST_CASE("move creates a missing destination rank directory")
    {
        TestSupport::TempDir tempDir;
        TestSupport::writeFile(tempDir.path() / "C" / "song.mp3");

        Library library(tempDir.path().string());
        library.move("song.mp3", Rank::C, Rank::SS);

        CHECK(fs::is_regular_file(tempDir.path() / "SS" / "song.mp3"));
    }

    TEST_CASE("move rejects a missing source")
    {
        TestSupport::TempDir tempDir;
        fs::create_directories(tempDir.path() / "A");
        Library library(tempDir.path().string());

        CHECK_THROWS_AS(library.move("missing.mp3", Rank::A, Rank::S), MusicError);
    }

    TEST_CASE("move refuses to overwrite an existing destination")
    {
        TestSupport::TempDir tempDir;
        TestSupport::writeFile(tempDir.path() / "A" / "song.mp3", "source");
        TestSupport::writeFile(tempDir.path() / "S" / "song.mp3", "destination");
        Library library(tempDir.path().string());

        CHECK_THROWS_AS(library.move("song.mp3", Rank::A, Rank::S), MusicError);
        CHECK(TestSupport::readFile(tempDir.path() / "A" / "song.mp3") == "source");
        CHECK(TestSupport::readFile(tempDir.path() / "S" / "song.mp3") == "destination");
    }

    TEST_CASE("path rejects empty names, dot segments and path separators")
    {
        TestSupport::TempDir tempDir;
        const Library library(tempDir.path().string());

        CHECK_THROWS_AS(library.path(Rank::A, ""), MusicError);
        CHECK_THROWS_AS(library.path(Rank::A, "."), MusicError);
        CHECK_THROWS_AS(library.path(Rank::A, ".."), MusicError);
        CHECK_THROWS_AS(library.path(Rank::A, "../outside.mp3"), MusicError);
        CHECK_THROWS_AS(library.path(Rank::A, "nested/song.mp3"), MusicError);
    }

    TEST_CASE("exists reports ordinary files and returns false for missing files")
    {
        TestSupport::TempDir tempDir;
        TestSupport::writeFile(tempDir.path() / "A" / "present.mp3");
        const Library library(tempDir.path().string());

        CHECK(library.exists(Rank::A, "present.mp3"));
        CHECK_FALSE(library.exists(Rank::A, "missing.mp3"));
    }

    TEST_CASE("list reports nested directories as warnings")
    {
        TestSupport::TempDir tempDir;
        fs::create_directories(tempDir.path() / "B" / "nested");
        const Library library(tempDir.path().string());
        const LibraryListing listing = library.list();

        CHECK(listing.songs.empty());
        REQUIRE(listing.warnings.size() == 1);
        CHECK(listing.warnings[0].find("subfolder") != std::string::npos);
    }

    TEST_CASE("list follows symlinks that point to regular MP3 files")
    {
        TestSupport::TempDir tempDir;
        const fs::path target = tempDir.path() / "outside.mp3";
        const fs::path link = tempDir.path() / "A" / "linked.mp3";
        TestSupport::writeFile(target);
        fs::create_directories(link.parent_path());
        fs::create_symlink(target, link);

        const Library library(tempDir.path().string());
        const LibraryListing listing = library.list();

        REQUIRE(listing.songs.size() == 1);
        CHECK(listing.songs[0].name == "linked.mp3");
        CHECK(listing.songs[0].rank == Rank::A);
    }

    TEST_CASE("broken symlinks are present to exists but warned about by list")
    {
        TestSupport::TempDir tempDir;
        const fs::path link = tempDir.path() / "A" / "broken.mp3";
        fs::create_directories(link.parent_path());
        fs::create_symlink(tempDir.path() / "missing-target.mp3", link);

        const Library library(tempDir.path().string());
        const LibraryListing listing = library.list();

        CHECK(library.exists(Rank::A, "broken.mp3"));
        CHECK(listing.songs.empty());
        REQUIRE(listing.warnings.size() == 1);
        CHECK(listing.warnings[0].find("not a regular file") != std::string::npos);
    }
}
