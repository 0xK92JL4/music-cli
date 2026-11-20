/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  GetCommand.cpp                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:55:13 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 22:55:23 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "commands/GetCommand.h"

#include "core/MusicError.h"
#include "services/Matcher.h"
#include "ui/Output.h"

namespace
{
    static const std::size_t MAX_RESULTS = 5;
    static const std::size_t COLUMN_GAP = 4;

    std::size_t displayWidth(const std::string &text)
    {
        std::size_t width = 0;

        for (unsigned char c : text)
        {
            if ((c & 0xC0) != 0x80)
            {
                ++width;
            }
        }
        return width;
    }

    std::string pad(const std::string &text, std::size_t width)
    {
        return text + std::string(width - displayWidth(text), ' ');
    }
}

std::string GetCommand::name() const
{
    return "get";
}

std::string GetCommand::syntax() const
{
    return "get <query> [--id-only]";
}

std::string GetCommand::description() const
{
    return "find the closest songs (best 5), --id-only prints only the best id";
}

std::vector<std::string> GetCommand::flags() const
{
    return {"--id-only"};
}

void GetCommand::printTable(const std::vector<Song> &songs)
{
    std::vector<std::vector<std::string>> rows = {{"ID", "MATCH", "RANK", "SCORE"}};
    std::vector<std::size_t> widths(4, 0);

    for (const Song &song : songs)
    {
        rows.push_back({std::to_string(song.id), Matcher::title(song.name), Ranks::toString(song.rank),
                        song.score ? std::to_string(*song.score) : "-"});
    }
    for (const auto &row : rows)
    {
        for (std::size_t i = 0; i < row.size(); ++i)
        {
            widths[i] = std::max(widths[i], displayWidth(row[i]));
        }
    }
    for (const auto &row : rows)
    {
        std::string line;

        for (std::size_t i = 0; i < row.size(); ++i)
        {
            bool last = i + 1 == row.size();

            line += last ? row[i] : pad(row[i], widths[i] + COLUMN_GAP);
        }
        Output::info(line);
    }
}

int GetCommand::execute(Context &context, const Args &args)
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

    std::vector<Song> matches = Matcher::find(context.songs().all(), query, MAX_RESULTS);

    if (matches.empty())
    {
        Output::error("no songs in the database (run 'music-cli scan')");
        return 1;
    }
    if (args.hasFlag("--id-only"))
    {
        Output::info(std::to_string(matches[0].id));
        return 0;
    }
    printTable(matches);
    return 0;
}
