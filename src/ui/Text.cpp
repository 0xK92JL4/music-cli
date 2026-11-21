/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Text.cpp                                               ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/21 13:32:59 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/21 13:33:41 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "ui/Text.h"

#include <clocale>
#include <cstring>
#include <cwchar>
#include <langinfo.h>

namespace
{
    char32_t nextCodePoint(const std::string &text, std::size_t &index)
    {
        unsigned char lead = static_cast<unsigned char>(text[index]);
        std::size_t length = (lead >> 5) == 0x6 ? 2 : (lead >> 4) == 0xE ? 3 : (lead >> 3) == 0x1E ? 4 : 0;

        if (lead < 0x80)
        {
            ++index;
            return lead;
        }
        if (length == 0 || index + length > text.size())
        {
            ++index;
            return 0xFFFD;
        }

        char32_t codePoint = lead & (0xFF >> (length + 1));

        for (std::size_t i = 1; i < length; ++i)
        {
            unsigned char next = static_cast<unsigned char>(text[index + i]);

            if ((next & 0xC0) != 0x80)
            {
                ++index;
                return 0xFFFD;
            }
            codePoint = (codePoint << 6) | (next & 0x3F);
        }
        index += length;
        return codePoint;
    }
}

void Text::initLocale()
{
    if (std::setlocale(LC_CTYPE, "") == nullptr || std::strcmp(nl_langinfo(CODESET), "UTF-8") != 0)
    {
        std::setlocale(LC_CTYPE, "C.UTF-8");
    }
}

std::size_t Text::width(const std::string &utf8)
{
    std::size_t columns = 0;

    for (std::size_t i = 0; i < utf8.size();)
    {
        char32_t codePoint = nextCodePoint(utf8, i);

        if (codePoint < 0x20 || (codePoint >= 0x7F && codePoint < 0xA0))
        {
            continue; // control characters take no column
        }

        int width = wcwidth(static_cast<wchar_t>(codePoint));

        columns += width < 0 ? 1 : static_cast<std::size_t>(width);
    }
    return columns;
}

std::string Text::pad(const std::string &utf8, std::size_t columns)
{
    std::size_t current = width(utf8);

    return current >= columns ? utf8 : utf8 + std::string(columns - current, ' ');
}
