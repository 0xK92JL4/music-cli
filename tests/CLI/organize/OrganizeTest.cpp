#include "../TestSupport.h"

TEST_CASE("organize rejects unexpected arguments")
{
    CHECK_CLI_REJECTS("organize", "unexpected");
}
