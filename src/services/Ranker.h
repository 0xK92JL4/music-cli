#pragma once

#include "core/Rank.h"
#include "core/Song.h"
#include "db/SongRepository.h"
#include "library/Library.h"

class Ranker
{
    private:
        Library &_library;
        SongRepository &_songs;

    public:
        Ranker(Library &library, SongRepository &songs);

        // Moves the file to the new rank folder, then updates the DB.
        // If the DB update fails the file is moved back, so folders and DB never disagree.
        // Throws (and changes nothing) if the file is missing or the target already has that name.
        void setRank(const Song &song, Rank rank);
};
