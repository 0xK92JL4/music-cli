/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  commands.h                                             ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/19 11:37:22 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/19 11:37:34 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include <string_view>

using CommandFn = int (*)(int, char **);

struct Command
{
    std::string_view name;
    std::string_view description;
    CommandFn execute;
};

int check_cmd(int argc, char **argv);
int scan_cmd(int argc, char **argv);
int playlist_sync_cmd(int argc, char **argv);

int exec_cmd(int argc, char **argv);
int usage();
