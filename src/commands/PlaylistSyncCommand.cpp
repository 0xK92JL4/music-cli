/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  PlaylistSyncCommand.cpp                                ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:57:17 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 22:57:22 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "commands/PlaylistSyncCommand.h"
#include "commands/ReportPrinter.h"
#include "core/MusicError.h"
#include "services/PlaylistSync.h"
#include "ui/Output.h"

std::string PlaylistSyncCommand::name() const
{
    return "playlist-sync";
}

std::string PlaylistSyncCommand::syntax() const
{
    return "playlist-sync";
}

std::string PlaylistSyncCommand::description() const
{
    return "rewrite the cmus playlists (SS, S, A, B, C, S+, A+) from the database";
}

std::vector<std::string> PlaylistSyncCommand::flags() const
{
    return {};
}

void PlaylistSyncCommand::sync(Context &context)
{
    PlaylistSync playlists(context.songs(), context.library(), context.playlistsDir());
    SyncReport report = playlists.run();
    std::string summary;

    for (const PlaylistInfo &playlist : report.playlists)
    {
        summary += (summary.empty() ? "" : ", ") + playlist.name + " " + std::to_string(playlist.count);
    }
    ReportPrinter::printWarnings(report.warnings);
    Output::ok("playlists synced: " + summary);
}

int PlaylistSyncCommand::execute(Context &context, const Args &)
{
    sync(context);
    return 0;
}

void PlaylistSyncCommand::refresh(Context &context)
{
    try
    {
        sync(context);
    }
    catch (const MusicError &error)
    {
        throw MusicError(std::string("playlist sync failed: ") + error.what()
            + " (the database was updated, run 'music-cli playlist-sync' to retry)");
    }
}
