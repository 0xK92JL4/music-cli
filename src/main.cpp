/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  main.cpp                                               ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/19 11:31:37 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/19 11:42:01 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include <iostream>

#include "commands/commands.h"

int main(int ac, char **av)
{
    if (ac < 2)
        return usage();

    const std::string_view cmd = av[1];

    if (cmd == "help" || cmd == "-h" || cmd == "--help")
        return usage();

    return exec_cmd(ac - 1, av + 1);
}
