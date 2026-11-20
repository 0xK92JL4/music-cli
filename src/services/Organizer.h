#pragma once

#include "db/SongRepository.h"
#include "library/Library.h"

#include <string>
#include <vector>

struct OrganizeMove
{
    std::string name;
    Rank from; // folder the file is in now
    Rank to;   // folder of its DB rank
};

struct OrganizePlan
{
    std::vector<OrganizeMove> moves;
    std::vector<std::string> skipped; // not movable: the same filename sits in several folders
};

struct OrganizeResult
{
    std::vector<OrganizeMove> moved;
    std::vector<std::string> failed; // reasons, each already names the file
};

// Makes the folders mirror the DB ranks (the DB is the truth). Songs with no file are not its business.
class Organizer
{
    private:
        Library &_library;
        const SongRepository &_songs;

    public:
        Organizer(Library &library, const SongRepository &songs);

        OrganizePlan plan() const; // read-only, this is the dry run
        OrganizeResult apply(const OrganizePlan &plan); // never stops at the first failure
};
