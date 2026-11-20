#pragma once

#include "core/Rank.h"
#include "library/LibraryEntry.h"

#include <string>

// The only place that knows how a song maps to a path: <root>/<RANK>/<name>.
// Construction never touches the disk, so a missing root only fails when it is used.
class Library
{
    private:
        std::string _root;

        void requireRoot() const;

    public:
        explicit Library(const std::string &root);

        std::string folderPath(Rank rank) const;
        std::string path(Rank rank, const std::string &name) const; // throws on a name that is not a plain filename
        bool exists(Rank rank, const std::string &name) const;

        LibraryListing list() const;                                // walks SS, S, A, B, C only
        void move(const std::string &name, Rank from, Rank to);     // refuses to overwrite
};
