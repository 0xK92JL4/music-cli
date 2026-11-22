#pragma once

#include <string>
#include <vector>

namespace Process
{
    // Runs a program and waits for it. No shell is involved, so arguments are never parsed
    // or expanded: a song title with quotes or $(...) is just text.
    // Returns the exit status, or 127 if the program could not be started (or was killed).
    // `quiet` sends its stdout and stderr to /dev/null.
    int run(const std::vector<std::string> &command, bool quiet);
}
