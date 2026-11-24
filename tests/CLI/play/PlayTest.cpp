#include "../TestSupport.h"

TEST_CASE("play rejects missing target")
{
    CHECK_CLI_REJECTS("play");
}
