/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Text.h                                                 ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/21 13:33:45 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/21 13:34:25 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include <cstddef>
#include <string>

// Terminal text helpers. Widths are in columns, not bytes or characters:
// CJK and emoji take 2, combining accents take 0.
class Text
{
    private:
        Text() = delete;

    public:
        static void initLocale();

        static std::size_t width(const std::string &utf8);
        static std::string pad(const std::string &utf8, std::size_t columns);
};
