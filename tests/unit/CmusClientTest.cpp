#include "services/CmusClient.h"

#include <doctest/doctest.h>

TEST_SUITE("CmusClient")
{
    TEST_CASE("parseFile extracts the file line from cmus status output")
    {
        const std::string status =
            "status playing\n"
            "file /home/user/Music/Artist - Song.mp3\n"
            "duration 200\n"
            "tag artist Artist\n";

        CHECK(CmusClient::parseFile(status) == "/home/user/Music/Artist - Song.mp3");
    }

    TEST_CASE("parseFile returns an empty string when no file line exists")
    {
        CHECK(CmusClient::parseFile("").empty());
        CHECK(CmusClient::parseFile("status stopped\nduration 0\n").empty());
    }

    TEST_CASE("parseFile returns the first file entry")
    {
        const std::string status =
            "file /first/song.mp3\n"
            "file /second/song.mp3\n";

        CHECK(CmusClient::parseFile(status) == "/first/song.mp3");
    }
}
