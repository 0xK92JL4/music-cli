#include "../TestSupport.h"

TEST_CASE("Commands fail when database is unavailable" *
          doctest::test_suite("CLI"))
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

        fs::remove(environment.dbPath());

        const ProcessResult result = runCli(args);

        INFO("Command: " << args[0]);
        CHECK(result.exitCode != 0);
    }
}
