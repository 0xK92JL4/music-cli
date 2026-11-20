/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Args.h                                                 ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 10:31:04 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 10:33:00 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#ifndef ARGS_H
#define ARGS_H

#include <cstddef>
#include <set>
#include <string>
#include <vector>

// music-cli <command> [positionals...] [--flags...]
// Only tokens starting with "--" are flags, so "-999" stays a positional.
class Args
{
private:
    std::string _command;
    std::vector<std::string> _positionals;
    std::set<std::string> _flags;

    static bool isFlag(const std::string &token);

public:
    Args(int argc, char **argv);

    const std::string &command() const;                     // "" if none given
    const std::string &positional(std::size_t index) const; // throws MusicError if missing
    std::size_t positionalCount() const;
    bool hasFlag(const std::string &flag) const;            // e.g. "--yes"
};

#endif
