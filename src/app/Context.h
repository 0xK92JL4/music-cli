/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Context.h                                              ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 10:33:30 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 10:33:32 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#ifndef CONTEXT_H
#define CONTEXT_H

#include <string>

// Shared state handed to every command.
// Step 1: only the expanded config paths. Database and Library are added later.
class Context
{
private:
    std::string _musicDir;
    std::string _playlistsDir;
    std::string _dbPath;

    static std::string expandHome(const std::string &path);

public:
    Context();

    const std::string &musicDir() const;
    const std::string &playlistsDir() const;
    const std::string &dbPath() const;
};

#endif
