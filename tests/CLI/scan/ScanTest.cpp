#include "../TestSupport.h"

TEST_CASE("scan rejects unexpected arguments")
{
    CHECK_CLI_REJECTS("scan", "unexpected");
}
