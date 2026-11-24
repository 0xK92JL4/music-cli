#include "TestSupport.h"

TEST_CASE("CLI displays usage when no command is provided")
{
    TestEnvironment environment;

    const ProcessResult result = runCli({});

    CHECK(result.output.find("usage: music-cli") != std::string::npos);
}
