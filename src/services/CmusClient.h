#pragma once

#include <string>

// Talks to a running cmus through `cmus-remote`.
class CmusClient
{
    private:
        CmusClient() = delete;

    public:
        // Full path of the playing (or paused) file. Throws MusicError if cmus is unreachable or stopped.
        static std::string currentFile();

        // Extracts the "file <path>" line from `cmus-remote -Q` output, "" if there is none.
        static std::string parseFile(const std::string &status);

        // Replaces this process with cmus. Only returns by throwing (cmus not installed...).
        static void launch();
};
