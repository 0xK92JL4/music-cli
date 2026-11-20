#pragma once

#include "db/Database.h"
#include "db/SongRepository.h"
#include "library/Library.h"
#include "library/LibraryEntry.h"

#include <vector>

// What scan would change. A renamed file shows up as one removed + one added.
struct ScanDiff
{
    std::vector<LibraryEntry> added; // rank = the folder the file is in
    std::vector<Song> removed;       // DB entries whose file exists nowhere

    bool empty() const
    {
        return added.empty() && removed.empty();
    }
};

// Assumes the scan-mode integrity check passed (no duplicates, nothing misplaced).
class Scanner
{
    private:
        Database &_db;
        SongRepository &_songs;
        const Library &_library;

    public:
        Scanner(Database &db, SongRepository &songs, const Library &library);

        ScanDiff diff() const;               // read-only
        void apply(const ScanDiff &diff);    // all or nothing (one transaction)
};
