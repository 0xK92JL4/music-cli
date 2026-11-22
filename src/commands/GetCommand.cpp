/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  GetCommand.cpp                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:55:13 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/21 19:50:12 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "commands/GetCommand.h"

#include "commands/SongTarget.h"
#include "core/MusicError.h"
#include "services/Matcher.h"
#include "ui/Output.h"
#include "ui/Text.h"

#include <optional>

namespace
{
    static const std::size_t MAX_RESULTS = 5;
    static const std::size_t COLUMN_GAP = 4;

    enum class Field
    {
        Id,
        Name,
        Rank,
        Score
    };

    struct FieldFlag
    {
        const char *flag;
        Field field;
    };

    static const FieldFlag FIELD_FLAGS[] = {
        {"--id-only", Field::Id},
        {"--name-only", Field::Name},
        {"--rank-only", Field::Rank},
        {"--score-only", Field::Score}
    };

    std::string valueOf(const Song &song, Field field)
    {
        switch (field)
        {
            case Field::Id:
                return std::to_string(song.id);
            case Field::Name:
                return Matcher::title(song.name);
            case Field::Rank:
                return Ranks::toString(song.rank);
            case Field::Score:
                break;
        }
        return song.score ? std::to_string(*song.score) : "-";
    }

    // The one field asked for with a --xxx-only flag, if any.
    std::optional<Field> requestedField(const Args &args)
    {
        std::optional<Field> requested;

        for (const FieldFlag &entry : FIELD_FLAGS)
        {
            if (!args.hasFlag(entry.flag))
            {
                continue;
            }
            if (requested)
            {
                throw MusicError("choose only one of --id-only, --name-only, --rank-only, --score-only");
            }
            requested = entry.field;
        }
        return requested;
    }

    // A popup uses a proportional font, so padding with spaces cannot align columns there.
    void printCompact(const std::vector<Song> &songs)
    {
        for (const Song &song : songs)
        {
            Output::info(valueOf(song, Field::Name) + " (" + valueOf(song, Field::Rank) + ", "
                + valueOf(song, Field::Score) + ")");
        }
    }
}

std::string GetCommand::name() const
{
    return "get";
}

std::string GetCommand::syntax() const
{
    return "get <query|--current> [--<id|name|rank|score>-only]";
}

std::string GetCommand::description() const
{
    return "find the closest songs (best 5), or the song playing now";
}

std::vector<std::string> GetCommand::flags() const
{
    return {"--id-only", "--name-only", "--rank-only", "--score-only", "--current"};
}

void GetCommand::printTable(const std::vector<Song> &songs)
{
    std::vector<std::vector<std::string>> rows = {{"ID", "MATCH", "RANK", "SCORE"}};
    std::vector<std::size_t> widths(4, 0);

    for (const Song &song : songs)
    {
        rows.push_back({valueOf(song, Field::Id), valueOf(song, Field::Name), valueOf(song, Field::Rank),
                        valueOf(song, Field::Score)});
    }
    for (const auto &row : rows)
    {
        for (std::size_t i = 0; i < row.size(); ++i)
        {
            widths[i] = std::max(widths[i], Text::width(row[i]));
        }
    }
    for (const auto &row : rows)
    {
        std::string line;

        for (std::size_t i = 0; i < row.size(); ++i)
        {
            bool last = i + 1 == row.size();

            line += last ? row[i] : Text::pad(row[i], widths[i] + COLUMN_GAP);
        }
        Output::info(line);
    }
}

int GetCommand::execute(Context &context, const Args &args)
{
    std::optional<Field> only = requestedField(args);
    std::vector<Song> matches;

    if (args.hasFlag("--current"))
    {
        if (args.positionalCount() > 0)
        {
            throw MusicError("usage: " + syntax());
        }
        matches.push_back(SongTarget::current(context));
    }
    else
    {
        std::string query;

        for (std::size_t i = 0; i < args.positionalCount(); ++i)
        {
            query += (i == 0 ? "" : " ") + args.positional(i);
        }
        if (query.empty())
        {
            throw MusicError("usage: " + syntax());
        }
        matches = Matcher::find(context.songs().all(), query, MAX_RESULTS);
    }

    if (matches.empty())
    {
        Output::error("no songs in the database (run 'music-cli scan')");
        return 1;
    }
    if (only)
    {
        Output::info(valueOf(matches[0], *only));
        return 0;
    }
    if (Output::notifying())
    {
        printCompact(matches);
        return 0;
    }
    printTable(matches);
    return 0;
}
