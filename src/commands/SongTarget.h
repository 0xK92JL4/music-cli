/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  SongTarget.h                                           ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:55:39 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 22:55:47 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include "app/Args.h"
#include "app/Context.h"
#include "core/Song.h"

#include <cstddef>
#include <string>

class SongTarget
{
    private:
        Song _song;
        std::size_t _valueIndex;
        std::string _usage;

        SongTarget(const Song &song, std::size_t valueIndex, const std::string &usage);

    public:
        static Song current(Context &context); // the song cmus is playing, throws if it is not in the DB
        static SongTarget resolve(Context &context, const Args &args, const std::string &usage);

        const Song &song() const;
        const std::string &value(const Args &args) const;
};
