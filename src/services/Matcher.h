#pragma once

#include "core/Song.h"

#include <cstddef>
#include <string>
#include <vector>

// Fuzzy title search, ignoring case and accents ("ete" finds "Été"). Always returns the best `limit` songs,
// weak matches included, so the caller never gets an empty answer from a non-empty library.
//
// Ranking, best first:
//   1. exact title   2. title starts with the query   3. title contains the query
//   4. everything else, by edit distance (Levenshtein)
// Inside 1-3 a shorter title is closer; ties fall back to name, then id.
class Matcher
{
    private:
        Matcher() = delete;

    public:
        static std::string title(const std::string &name); // "Song.mp3" -> "Song"
        static std::vector<Song> find(const std::vector<Song> &songs, const std::string &query, std::size_t limit);
};
