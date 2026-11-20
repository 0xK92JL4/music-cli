#pragma once

#include "db/SongRepository.h"
#include "library/Library.h"

#include <cstddef>
#include <string>
#include <vector>

struct PlaylistInfo
{
    std::string name;
    std::size_t count;
};

struct SyncReport
{
    std::vector<PlaylistInfo> playlists; // in the order they were written
    std::vector<std::string> warnings;   // songs left out because their file is not where the DB says
};

// Rewrites the cmus playlists from the DB: SS, S, A, B, C, plus S+ (SS+S) and A+ (SS+S+A).
// One absolute path per line, in DB id order. Never touches the music files.
class PlaylistSync
{
    private:
        const SongRepository &_songs;
        const Library &_library;
        std::string _directory;

        void writePlaylist(const std::string &name, const std::vector<std::string> &paths) const;

    public:
        PlaylistSync(const SongRepository &songs, const Library &library, const std::string &directory);

        SyncReport run() const; // creates the directory if needed, deletes cmus' "default" playlist
};
