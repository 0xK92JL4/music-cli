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
    TEST_CASE("title removes the mp3 extension case-insensitively")
    {
        CHECK(Matcher::title("Yesterday.mp3") == "Yesterday");
        CHECK(Matcher::title("Yesterday.MP3") == "Yesterday");
        CHECK(Matcher::title("Yesterday.Mp3") == "Yesterday");
        CHECK(Matcher::title("NoExtension") == "NoExtension");
        CHECK(Matcher::title("song.mp3.backup") == "song.mp3.backup");
    }

    TEST_CASE("title leaves a filename consisting only of the extension unchanged")
    {
        CHECK(Matcher::title(".mp3") == ".mp3");
    }

    TEST_CASE("find ranks an exact title match before other results")
    {
        const std::vector<Song> songs = sampleSongs();
        const std::vector<Song> matches = Matcher::find(songs, "Yesterday", 3);

        REQUIRE(matches.size() == 3);
        CHECK(matches[0].id == 1);
    }

    TEST_CASE("exact, prefix and substring matches have that precedence")
    {
        const std::vector<Song> songs = {
            {4, "prelude-alpha.mp3", Rank::A, std::nullopt},
            {3, "alphabet.mp3", Rank::A, std::nullopt},
            {1, "alpha.mp3", Rank::A, std::nullopt},
        };
        const std::vector<Song> matches = Matcher::find(songs, "alpha", 3);

        REQUIRE(matches.size() == 3);
        CHECK(matches[0].id == 1);
        CHECK(matches[1].id == 3);
        CHECK(matches[2].id == 4);
    }

    TEST_CASE("matching is case-insensitive and ignores supported Latin accents")
    {
        const std::vector<Song> songs = sampleSongs();
        const std::vector<Song> matches = Matcher::find(songs, "cafe", 1);

        REQUIRE(matches.size() == 1);
        CHECK(matches[0].id == 3);
        CHECK(Matcher::isClose(songs[2], "CAFÉ"));
    }

    TEST_CASE("isClose accepts exact and substring matches and rejects a distant query")
    {
        const Song song = sampleSongs()[0];

        CHECK(Matcher::isClose(song, "Yesterday"));
        CHECK(Matcher::isClose(song, "ster"));
        CHECK_FALSE(Matcher::isClose(song, "completely unrelated phrase"));
        CHECK(Matcher::similarity(song, "Yesterday") == 100);
    }

    TEST_CASE("find returns no results for an empty collection")
    {
        CHECK(Matcher::find({}, "anything", 10).empty());
    }

    TEST_CASE("find respects zero, exact and oversized result limits")
    {
        const std::vector<Song> songs = sampleSongs();

        CHECK(Matcher::find(songs, "Yesterday", 0).empty());
        CHECK(Matcher::find(songs, "Yesterday", 1).size() == 1);
        CHECK(Matcher::find(songs, "Yesterday", 100).size() == songs.size());
    }

    TEST_CASE("find breaks otherwise equal matches deterministically")
    {
        const std::vector<Song> songs = {
            {9, "Same.mp3", Rank::A, std::nullopt},
            {2, "Same.mp3", Rank::B, std::nullopt},
            {5, "Same.mp3", Rank::S, std::nullopt},
        };
        const std::vector<Song> matches = Matcher::find(songs, "Same", 3);

        REQUIRE(matches.size() == 3);
        CHECK(matches[0].id == 2);
        CHECK(matches[1].id == 5);
        CHECK(matches[2].id == 9);
    }

    TEST_CASE("similarity scores remain within the documented percentage range")
    {
        const Song song = sampleSongs()[0];

        CHECK(Matcher::similarity(song, "Yesterday") == 100);
        CHECK(Matcher::similarity(song, "ster") >= 0);
        CHECK(Matcher::similarity(song, "ster") <= 100);
        CHECK(Matcher::similarity(song, "a very long unrelated query") >= 0);
        CHECK(Matcher::similarity(song, "a very long unrelated query") <= 100);
    }
}
