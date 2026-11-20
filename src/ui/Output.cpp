/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Output.cpp                                             ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 10:37:27 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 10:37:29 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "ui/Output.h"

#include <unistd.h>

namespace
{
    static const char *const COLOR_GREEN = "\033[32m";
    static const char *const COLOR_YELLOW = "\033[33m";
    static const char *const COLOR_RED = "\033[31m";
    static const char *const COLOR_RESET = "\033[0m";
}

bool Output::_quiet = false;

void Output::setQuiet(bool quiet)
{
    _quiet = quiet;
}

void Output::print(std::FILE *stream, const char *color, const char *symbol, const std::string &message)
{
    bool useColor = isatty(fileno(stream)) != 0;

    if (stream == stderr)
    {
        std::fflush(stdout);
    }

    if (*symbol == '\0')
    {
        std::fprintf(stream, "%s\n", message.c_str());
    }
    else if (useColor)
    {
        std::fprintf(stream, "%s%s%s %s\n", color, symbol, COLOR_RESET, message.c_str());
    }
    else
    {
        std::fprintf(stream, "%s %s\n", symbol, message.c_str());
    }
}

void Output::info(const std::string &message)
{
    if (!_quiet)
    {
        print(stdout, "", "", message);
    }
}

void Output::ok(const std::string &message)
{
    if (!_quiet)
    {
        print(stdout, COLOR_GREEN, "✓", message);
    }
}

void Output::warn(const std::string &message)
{
    if (!_quiet)
    {
        print(stdout, COLOR_YELLOW, "!", message);
    }
}

void Output::error(const std::string &message)
{
    print(stderr, COLOR_RED, "✗", message);
}
