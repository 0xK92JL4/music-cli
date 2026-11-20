/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Output.h                                               ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 10:37:15 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 10:52:03 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include <cstdio>
#include <string>

class Output
{
    private:
        static bool _quiet;

        Output() = delete;
        static void print(std::FILE *stream, const char *color, const char *symbol, const std::string &message);

    public:
        static void setQuiet(bool quiet);

        static void info(const std::string &message);
        static void ok(const std::string &message);
        static void warn(const std::string &message);
        static void error(const std::string &message);
};
