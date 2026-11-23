#include "core/Song.h"
#include "services/Matcher.h"

#include <doctest/doctest.h>

#include <vector>

namespace
{
    std::vector<Song> sampleSongs()
    {
        return {
            {1, "Yesterday.mp3", Rank::A, 9},
            {2, "Yellow Submarine.mp3", Rank::B, 7},
            {3, "Caf\xC3\xA9.mp3", Rank::S, 10},
        };
    }
}

TEST_SUITE("Matcher")
{
    TEST_CASE("title removes the mp3 extension")
    {
        CHECK(Matcher::title("Yesterday.mp3") == "Yesterday");
        CHECK(Matcher::title("Yesterday.MP3") == "Yesterday");
        CHECK(Matcher::title("NoExtension") == "NoExtension");
    }

    TEST_CASE("find ranks an exact title match before other results")
    {
        const std::vector<Song> songs = sampleSongs();
        const std::vector<Song> matches = Matcher::find(songs, "Yesterday", 3);

        REQUIRE(matches.size() == 3);
        CHECK(matches[0].id == 1);
    }

    TEST_CASE("matching is case-insensitive and ignores supported Latin accents")
    {
        const std::vector<Song> songs = sampleSongs();
        const std::vector<Song> matches = Matcher::find(songs, "cafe", 1);

        REQUIRE(matches.size() == 1);
        CHECK(matches[0].id == 3);
    }

    TEST_CASE("exact and substring matches are accepted")
    {
        const Song song = sampleSongs()[0];

        CHECK(Matcher::isClose(song, "Yesterday"));
        CHECK(Matcher::isClose(song, "ster"));
        CHECK(Matcher::similarity(song, "Yesterday") == 100);
    }

    TEST_CASE("find respects its result limit")
    {
        const std::vector<Song> songs = sampleSongs();

        CHECK(Matcher::find(songs, "y", 0).empty());
        CHECK(Matcher::find(songs, "Yesterday", 1).size() == 1);
    }
}
