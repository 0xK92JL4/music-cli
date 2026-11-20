#pragma once

#include "core/Rank.h"

#include <string>
#include <vector>

// An mp3 found on disk. `rank` is the folder it currently sits in, not necessarily its DB rank.
struct LibraryEntry
{
    std::string name;
    Rank rank;
};

// Result of walking the rank folders: the songs found, plus what was skipped and why
// (e.g. "S/notes.txt: not an mp3 file"). Never printed here, the caller decides.
struct LibraryListing
{
    std::vector<LibraryEntry> songs;
    std::vector<std::string> warnings;
};
