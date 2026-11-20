#include "commands/Command.h"

#include <algorithm>

bool Command::accepts(const std::string &flag) const
{
    std::vector<std::string> allowed = flags();

    return std::find(allowed.begin(), allowed.end(), flag) != allowed.end();
}
