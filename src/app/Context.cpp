/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Context.cpp                                            ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 10:33:45 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 10:52:59 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "app/Context.h"

#include "config/config.h"
#include "core/MusicError.h"

#include <cstdlib>

std::string Context::expandHome(const std::string &path)
{
    if (path.empty() || path[0] != '~')
    {
        return path;
    }

    const char *home = std::getenv("HOME");
    if (home == nullptr)
    {
        throw MusicError("HOME is not set, cannot expand '~' in config");
    }
    return std::string(home) + path.substr(1);
}

Context::Context()
    : _musicDir(expandHome(Config::MUSIC_DIR))
    , _playlistsDir(expandHome(Config::CMUS_PLAYLISTS_DIR))
    , _dbPath(expandHome(Config::DB_PATH))
    , _database(_dbPath)
    , _songs(_database)
    , _library(_musicDir)
{
}

const std::string &Context::musicDir() const
{
    return _musicDir;
}

const std::string &Context::playlistsDir() const
{
    return _playlistsDir;
}

const std::string &Context::dbPath() const
{
    return _dbPath;
}

Database &Context::database()
{
    return _database;
}

SongRepository &Context::songs()
{
    return _songs;
}

Library &Context::library()
{
    return _library;
}
