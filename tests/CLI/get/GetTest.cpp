#include "../TestSupport.h"

TEST_CASE("get rejects missing query")
{
    CHECK_CLI_REJECTS("get");
}
