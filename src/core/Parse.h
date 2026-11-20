#pragma once

#include <string>

namespace Parse
{
    // Strict: the whole text must be an integer ("-999" ok, "12abc", "", "1.5" and out-of-range are not).
    // `what` names the value in the error message ("score", "song id"...).
    int integer(const std::string &text, const std::string &what);
}
