/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  commands.cpp                                           ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/19 11:37:10 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/19 12:03:33 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "commands.h"

#include <iostream>
#include <iomanip>

static const Command commands[] = {
    {"check",         "Check database integrity", check_cmd},
    {"scan",          "Scan music folder",        scan_cmd},
    {"playlist-sync", "Synchronize playlists",    playlist_sync_cmd},
};

static constexpr int command_count =
    sizeof(commands) / sizeof(commands[0]);

int exec_cmd(int argc, char **argv)
{
    std::string_view name = argv[0];

    for (const Command &cmd : commands)
    {
        if (cmd.name == name)
            return cmd.execute(argc, argv);
    }

    std::cerr << "Unknown command: " << name << '\n';
    return usage();
}

int usage()
{
    std::cout << "Usage: program <command> [options]\n\n";
    std::cout << "Commands:\n";

    for (const Command &cmd : commands)
    {
        std::cout << "  "
                  << std::left << std::setw(18) << cmd.name
                  << cmd.description << '\n';
    }

    std::cout << "\nOptions:\n"
              << "  -h, --help        Show this help\n";

    return 0;
}
