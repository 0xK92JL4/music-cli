#pragma once

#include <string>

class Prompt
{
    private:
        Prompt() = delete;

    public:
        // Prints the question and reads one line. Only "y" / "yes" (any case) is a yes;
        // anything else, including end of input, is a no.
        static bool confirm(const std::string &question);
};
