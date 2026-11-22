/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Color.h                                                ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/22 13:48:49 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/22 14:11:52 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include <cstdio>
#include <string>

class Color
{
    private:
        Color() = delete;

    public:
        static bool enabled(std::FILE *stream);

        static std::string reset();
        static std::string bold();

        static std::string heat(int percent);

        static std::string paint(const std::string &text, const std::string &sequence);

        static std::string gold();
        static std::string silver();
        static std::string green();
        static std::string blue();
        static std::string purple();
        static std::string pink();
};
