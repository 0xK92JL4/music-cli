#include "../TestSupport.h"

TEST_CASE("rate rejects missing arguments")
{
    CHECK_CLI_REJECTS("rate");
}
