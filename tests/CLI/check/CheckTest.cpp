#include "../TestSupport.h"

TEST_CASE("check rejects unexpected arguments")
{
    CHECK_CLI_REJECTS("check", "unexpected");
}
