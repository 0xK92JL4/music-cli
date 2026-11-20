#pragma once

#include <array>
#include <string>

// Ordered best to worst, so a smaller value is a better rank.
enum class Rank
{
    SS,
    S,
    A,
    B,
    C
};

namespace Ranks
{
    const std::array<Rank, 5> &all();
    Rank parse(const std::string &text);
    std::string toString(Rank rank);

    // True if `rank` is `threshold` or better: isAtLeast(SS, S) is true, isAtLeast(A, S) is false.
    bool isAtLeast(Rank rank, Rank threshold);
}
