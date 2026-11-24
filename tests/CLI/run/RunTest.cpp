#include "../TestSupport.h"

TEST_CASE("run rejects unexpected arguments")
{
    CHECK_CLI_REJECTS("run", "unexpected");
}
