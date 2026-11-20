#pragma once

#include "app/Args.h"
#include "app/Context.h"
#include "core/Song.h"

#include <cstddef>
#include <string>

// The song a command acts on: "<id>" or "--current" (the file cmus is playing).
//   rate 42 85        -> song 42, value "85"
//   rate --current 85 -> playing song, value "85"
class SongTarget
{
    private:
        Song _song;
        std::size_t _valueIndex;
        std::string _usage;

        SongTarget(const Song &song, std::size_t valueIndex, const std::string &usage);

    public:
        static SongTarget resolve(Context &context, const Args &args, const std::string &usage);

        const Song &song() const;
        const std::string &value(const Args &args) const; // the one argument after the target, else a usage error
};
