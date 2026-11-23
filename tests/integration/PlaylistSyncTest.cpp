#include "db/Database.h"
#include "db/SongRepository.h"
#include "library/Library.h"
#include "services/PlaylistSync.h"

#include <doctest/doctest.h>

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include "support/TempDir.h"

TEST_SUITE("PlaylistSync integration")
{
    TEST_CASE("writes rank and aggregate playlists and reports missing files")
    {
        TestSupport::TempDir tempDir;
        const auto root = tempDir.path() / "music";
        const auto playlistDirectory = tempDir.path() / "playlists";
        TestSupport::writeFile(root / "SS" / "top.mp3");
        TestSupport::writeFile(root / "S" / "great.mp3");
        TestSupport::writeFile(root / "A" / "good.mp3");
        TestSupport::writeFile(playlistDirectory / "default", "old default\n");

        Database database((tempDir.path() / "library.sqlite3").string());
        SongRepository songs(database);
        songs.insert("top.mp3", Rank::SS);
        songs.insert("great.mp3", Rank::S);
        songs.insert("good.mp3", Rank::A);
        songs.insert("missing.mp3", Rank::B);
        Library library(root.string());
        PlaylistSync sync(songs, library, playlistDirectory.string());

        const SyncReport report = sync.run();

        REQUIRE(report.playlists.size() == 7);
        CHECK(report.playlists[0].name == "SS");
        CHECK(report.playlists[0].count == 1);
        CHECK(report.playlists[1].name == "S");
        CHECK(report.playlists[1].count == 1);
        CHECK(report.playlists[2].name == "A");
        CHECK(report.playlists[2].count == 1);
        CHECK(report.playlists[3].name == "B");
        CHECK(report.playlists[3].count == 0);
        CHECK(report.playlists[5].name == "S+");
        CHECK(report.playlists[5].count == 2);
        CHECK(report.playlists[6].name == "A+");
        CHECK(report.playlists[6].count == 3);

        REQUIRE(report.warnings.size() == 1);
        CHECK(report.warnings[0].find("missing.mp3") != std::string::npos);
        CHECK(std::filesystem::is_regular_file(playlistDirectory / "SS"));
        CHECK(TestSupport::readFile(playlistDirectory / "SS") ==
              std::filesystem::absolute(root / "SS" / "top.mp3").string() + "\n");
        CHECK(TestSupport::readFile(playlistDirectory / "S+").find("great.mp3") != std::string::npos);
        CHECK(TestSupport::readFile(playlistDirectory / "A+").find("good.mp3") != std::string::npos);
        CHECK_FALSE(std::filesystem::exists(playlistDirectory / "default"));
    }
}
