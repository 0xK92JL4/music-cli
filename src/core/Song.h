#pragma once

#include "core/Rank.h"

#include <optional>
#include <string>

// One DB row. `name` is the filename only (e.g. "Song Example.mp3").
// `score` is empty for an unrated song (NULL in the DB).
struct Song
{
    int id;
    std::string name;
    Rank rank;
    std::optional<int> score;
};
