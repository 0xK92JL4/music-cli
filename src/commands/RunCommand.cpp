/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  RunCommand.cpp                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:57:01 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 22:57:11 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "commands/RunCommand.h"
#include "commands/ReportPrinter.h"
#include "services/CmusClient.h"
#include "services/IntegrityChecker.h"
#include "ui/Output.h"

std::string RunCommand::name() const
{
    return "run";
}

std::string RunCommand::syntax() const
{
    return "run";
}

std::string RunCommand::description() const
{
    return "check the library, then start cmus";
}

std::vector<std::string> RunCommand::flags() const
{
    return {};
}

int RunCommand::execute(Context &context, const Args &)
{
    IntegrityChecker checker(context.songs(), context.library());
    Report report = checker.run(CheckMode::Full);

    if (!report.ok())
    {
        ReportPrinter::print(report);
        Output::error("not starting cmus: fix the problems above first");
        return 1;
    }
    ReportPrinter::printWarnings(report);

    context.database().close();
    CmusClient::launch();
    return 1;
}
