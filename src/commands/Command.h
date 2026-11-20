/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Command.h                                              ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 10:34:19 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 10:34:21 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#ifndef COMMAND_H
#define COMMAND_H

#include "app/Args.h"
#include "app/Context.h"

#include <string>

class Command
{
public:
    virtual ~Command() = default;

    virtual std::string name() const = 0;
    virtual std::string usage() const = 0;
    virtual int execute(Context &context, const Args &args) = 0; // returns exit code
};

#endif
