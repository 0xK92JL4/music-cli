/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  PingCommand.h                                          ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 10:35:36 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 10:35:38 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#ifndef PING_COMMAND_H
#define PING_COMMAND_H

#include "commands/Command.h"

// Temporary command to prove the dispatch works. Removed once `check` exists.
class PingCommand : public Command
{
public:
    std::string name() const override;
    std::string usage() const override;
    int execute(Context &context, const Args &args) override;
};

#endif
