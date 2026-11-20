/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Output.h                                               ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 10:37:15 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 10:37:16 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#ifndef OUTPUT_H
#define OUTPUT_H

#include <cstdio>
#include <string>

// Static-only printer. Services never print, only commands and main use this.
class Output
{
private:
    static bool _quiet;

    Output() = delete;
    static void print(std::FILE *stream, const char *color, const char *symbol, const std::string &message);

public:
    static void setQuiet(bool quiet);

    static void info(const std::string &message);  // plain line, stdout
    static void ok(const std::string &message);    // ✓ green, stdout
    static void warn(const std::string &message);  // ! yellow, stdout
    static void error(const std::string &message); // ✗ red, stderr (never silenced)
};

#endif
