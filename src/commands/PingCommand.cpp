/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  PingCommand.cpp                                        ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 10:35:50 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 10:46:59 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "commands/PingCommand.h"

#include "ui/Output.h"

std::string PingCommand::name() const
{
    return "ping";
}

std::string PingCommand::usage() const
{
    return "ping [word] [--warn]   dummy command to test the dispatch";
}

std::vector<std::string> PingCommand::flags() const
{
    return {"--warn"};
}

int PingCommand::execute(Context &context, const Args &args)
{
    std::string word = args.positionalCount() > 0 ? args.positional(0) : "pong";

    Output::ok(word);
    Output::info("music dir: " + context.musicDir());
    if (args.hasFlag("--warn"))
    {
        Output::warn("warning demo");
    }
    return 0;
}
