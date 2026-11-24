#include "../TestSupport.h"

TEST_CASE("rank rejects missing arguments")
{
    CHECK_CLI_REJECTS("rank");
}
