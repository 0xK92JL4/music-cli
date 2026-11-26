#include "../TestSupport.h"

#include <sqlite3.h>

static void checkQuietResult(const std::vector<std::string> &args,
                             const ProcessResult &result)
{
    INFO("Command: " << args[0]);
    INFO("Exit code: " << result.exitCode);
    INFO("Output:\n" << result.output);

    if (result.exitCode == 0)
        CHECK(result.output.empty());
    else
        CHECK_FALSE(result.output.empty());
}

static void createEmptyDatabase(const fs::path &path)
{
    sqlite3 *db = nullptr;

    if (sqlite3_open(path.c_str(), &db) != SQLITE_OK)
    {
        const std::string error = db ? sqlite3_errmsg(db) : "unknown error";

        if (db)
            sqlite3_close(db);

        throw std::runtime_error("Cannot create test database: " + error);
    }

    sqlite3_close(db);
}

TEST_SUITE("common")
{
    TEST_CASE("--quiet preserves errors")
    {
        const std::vector<std::vector<std::string>> commands = {
            {"check"},
            {"get", "test"},
            {"organize"},
            {"play", "1"},
            {"playlist-sync"},
            {"rank", "1", "A"},
            {"rate", "1", "5"},
            {"run"},
            {"scan"}
        };

        for (const auto &args : commands)
        {
            TestEnvironment environment;

            const fs::path dbDirectory = environment.root() / "database";
            fs::create_directory(dbDirectory);
            environment.setDbPath(dbDirectory);

            std::vector<std::string> quietArgs = args;
            quietArgs.push_back("--quiet");

            const ProcessResult result = runCli(quietArgs);

            checkQuietResult(quietArgs, result);
        }
    }

    TEST_CASE("--quiet suppresses successful command output")
    {
        TestEnvironment environment;

        createEmptyDatabase(environment.dbPath());

        // TODO: Add valid music fixtures to environment.musicDir().
        // Run scan --yes to populate the database.

        const std::vector<std::vector<std::string>> commands = {
            {"check", "--quiet"},
            {"get", "1", "--quiet"},
            {"organize", "--quiet"}
        };

        for (const auto &args : commands)
        {
            const ProcessResult result = runCli(args);

            checkQuietResult(args, result);
        }
    }
}
