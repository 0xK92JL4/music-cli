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

    TEST_CASE("creates parent directories for a new database")
    {
        TestSupport::TempDir tempDir;
        const std::filesystem::path databasePath = tempDir.path() / "nested" / "data" / "library.sqlite3";

        CHECK_NOTHROW(Database(databasePath.string()));
        CHECK(std::filesystem::is_regular_file(databasePath));
    }

    TEST_CASE("reports invalid SQL as a MusicError")
    {
        TestSupport::TempDir tempDir;
        Database database((tempDir.path() / "library.sqlite3").string());

        CHECK_THROWS_AS(database.exec("INSERT INTO table_that_does_not_exist VALUES (1)"), MusicError);
    }

    TEST_CASE("close is idempotent and later execution reports a closed database")
    {
        TestSupport::TempDir tempDir;
        Database database((tempDir.path() / "library.sqlite3").string());

        database.close();
        CHECK_NOTHROW(database.close());
        CHECK(database.lastError() == "database is closed");
        CHECK_THROWS_AS(database.exec("SELECT 1"), MusicError);
    }

    TEST_CASE("database contents survive closing and reopening")
    {
        TestSupport::TempDir tempDir;
        const std::filesystem::path databasePath = tempDir.path() / "library.sqlite3";
        {
            Database database(databasePath.string());
            database.exec("INSERT INTO songs (name, rank) VALUES ('persistent.mp3', 'SS')");
        }
        {
            Database database(databasePath.string());
            database.exec("DELETE FROM songs WHERE name = 'missing.mp3'");
            CHECK(database.changes() == 0);
            database.exec("UPDATE songs SET score = 10 WHERE name = 'persistent.mp3'");
            CHECK(database.changes() == 1);
        }
        {
            Database database(databasePath.string());
            database.exec("DELETE FROM songs WHERE name = 'persistent.mp3'");
            CHECK(database.changes() == 1);
        }
    }
}
