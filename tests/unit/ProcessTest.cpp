#include "core/Process.h"

#include <doctest/doctest.h>

TEST_SUITE("Process")
{
    TEST_CASE("run returns the exit status of a successful command")
    {
        CHECK(Process::run({"/bin/true"}, true) == 0);
    }

    TEST_CASE("run returns a nonzero exit status")
    {
        CHECK(Process::run({"/bin/false"}, true) == 1);
    }

    TEST_CASE("run handles an empty command")
    {
        CHECK(Process::run({}, true) == 127);
    }

    TEST_CASE("run maps an executable lookup failure to its current failure code")
    {
        CHECK(Process::run({"/definitely/not/a/real/executable"}, true) == 127);
    }
}
