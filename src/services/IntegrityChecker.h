#pragma once

#include "db/SongRepository.h"
#include "library/Library.h"
#include "services/Report.h"

enum class CheckMode
{
    Full, // everything (check, run)
    Scan  // without Missing and Untracked: scan reports those itself
};

class IntegrityChecker
{
    private:
        const SongRepository &_songs;
        const Library &_library;

    public:
        IntegrityChecker(const SongRepository &songs, const Library &library);

        Report run(CheckMode mode) const; // read-only, throws MusicError if the music root is missing
};
