#include "../TestSupport.h"

TEST_CASE("playlist-sync rejects unexpected arguments")
{
    CHECK_CLI_REJECTS("playlist-sync", "unexpected");
}
