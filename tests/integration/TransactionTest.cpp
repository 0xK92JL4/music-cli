#include "db/Database.h"
#include "db/Transaction.h"

#include <doctest/doctest.h>

#include <stdexcept>

#include "support/TempDir.h"

TEST_SUITE("Transaction integration")
{
    TEST_CASE("commit keeps changes after the transaction object is destroyed")
    {
        TestSupport::TempDir tempDir;
        Database database((tempDir.path() / "library.sqlite3").string());

        {
            Transaction transaction(database);
            database.exec("INSERT INTO songs (name, rank) VALUES ('committed.mp3', 'A')");
            transaction.commit();
        }

        database.exec("DELETE FROM songs WHERE name = 'committed.mp3'");
        CHECK(database.changes() == 1);
    }

    TEST_CASE("destruction without commit rolls changes back")
    {
        TestSupport::TempDir tempDir;
        Database database((tempDir.path() / "library.sqlite3").string());

        {
            Transaction transaction(database);
            database.exec("INSERT INTO songs (name, rank) VALUES ('rolled-back.mp3', 'B')");
        }

        database.exec("DELETE FROM songs WHERE name = 'rolled-back.mp3'");
        CHECK(database.changes() == 0);
    }

    TEST_CASE("rollback also happens when stack unwinding leaves the transaction")
    {
        TestSupport::TempDir tempDir;
        Database database((tempDir.path() / "library.sqlite3").string());

        try
        {
            Transaction transaction(database);
            database.exec("INSERT INTO songs (name, rank) VALUES ('exception.mp3', 'C')");
            throw std::runtime_error("force stack unwinding");
        }
        catch (const std::runtime_error &)
        {
        }

        database.exec("DELETE FROM songs WHERE name = 'exception.mp3'");
        CHECK(database.changes() == 0);
    }
}
