#include "commands/ScanCommand.h"

#include "commands/ReportPrinter.h"
#include "services/IntegrityChecker.h"
#include "ui/Output.h"
#include "ui/Prompt.h"

std::string ScanCommand::name() const
{
    return "scan";
}

std::string ScanCommand::usage() const
{
    return "scan [--yes]   sync the database with the files on disk (asks to confirm)";
}

std::vector<std::string> ScanCommand::flags() const
{
    return {"--yes"};
}

void ScanCommand::printDiff(const ScanDiff &diff)
{
    if (!diff.added.empty())
    {
        Output::info("New songs (" + std::to_string(diff.added.size()) + "):");
        for (const LibraryEntry &entry : diff.added)
        {
            Output::info("  + " + Ranks::toString(entry.rank) + "/" + entry.name);
        }
    }
    if (!diff.removed.empty())
    {
        Output::info("Removed songs (" + std::to_string(diff.removed.size()) + "):");
        for (const Song &song : diff.removed)
        {
            std::string score = song.score ? std::to_string(*song.score) : "-";

            Output::info("  - " + song.name + " (id " + std::to_string(song.id)
                + ", rank " + Ranks::toString(song.rank) + ", score " + score + ")");
        }
    }
}

int ScanCommand::execute(Context &context, const Args &args)
{
    IntegrityChecker checker(context.songs(), context.library());
    Report report = checker.run(CheckMode::Scan);

    if (!report.ok())
    {
        ReportPrinter::print(report);
        Output::error("scan aborted: fix the problems above first");
        return 1;
    }
    ReportPrinter::printWarnings(report);

    Scanner scanner(context.database(), context.songs(), context.library());
    ScanDiff diff = scanner.diff();

    if (diff.empty())
    {
        Output::ok("library already up to date (" + std::to_string(report.songCount) + " songs)");
        return 0;
    }

    printDiff(diff);
    if (!args.hasFlag("--yes") && !Prompt::confirm("Apply? [y/N] "))
    {
        Output::info("aborted, nothing changed");
        return 1;
    }

    scanner.apply(diff);
    Output::ok(std::to_string(diff.added.size()) + " added, " + std::to_string(diff.removed.size()) + " removed");
    return 0;
}
