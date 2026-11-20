/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  config.h                                               ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 10:36:30 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 10:36:32 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#ifndef CONFIG_H
#define CONFIG_H

// Edit these values and recompile. A leading '~' is expanded from $HOME at startup.
namespace Config
{
    static const char *const MUSIC_DIR = "/media/Music";
    static const char *const CMUS_PLAYLISTS_DIR = "~/.config/cmus/playlists";
    static const char *const DB_PATH = "~/.local/share/music-cli/music.db";
}

#endif
