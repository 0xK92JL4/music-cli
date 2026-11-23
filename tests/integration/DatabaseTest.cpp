#include "core/MusicError.h"
#include "db/Database.h"

#include <doctest/doctest.h>

#include <filesystem>
#include <string>

#include "support/TempDir.h"

TEST_SUITE("Database integration")
{
    TEST_CASE("creates a database and persists rows in its songs table")
    {
        TestSupport::TempDir tempDir;
        const std::filesystem::path databasePath = tempDir.path() / "library.sqlite3";
        Database database(databasePath.string());

        database.exec("INSERT INTO songs (name, rank, score) VALUES ('song.mp3', 'A', 8)");
        CHECK(database.lastInsertId() == 1);
        CHECK(database.changes() == 1);

        database.exec("UPDATE songs SET score = 9 WHERE name = 'song.mp3'");
        CHECK(database.changes() == 1);
    }

    TEST_CASE("rejects duplicate song names through the schema constraint")
    {
        TestSupport::TempDir tempDir;
        Database database((tempDir.path() / "library.sqlite3").string());

        database.exec("INSERT INTO songs (name, rank) VALUES ('song.mp3', 'A')");
        CHECK_THROWS_AS(
            database.exec("INSERT INTO songs (name, rank) VALUES ('song.mp3', 'B')"),
            MusicError);
    }
}
