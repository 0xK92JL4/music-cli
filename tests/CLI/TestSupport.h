#pragma once

#include <filesystem>
#include <string>
#include <vector>

#include <doctest/doctest.h>

#ifndef MUSIC_CLI_TEST_BIN
#error "MUSIC_CLI_TEST_BIN must be defined"
#endif

namespace fs = std::filesystem;

struct ProcessResult
{
    int exitCode;
    std::string output;
};

ProcessResult runCli(const std::vector<std::string> &args);

class TestEnvironment
{
    private:
        struct SavedEnv
        {
            std::string name;
            std::string value;
            bool existed;
        };

        fs::path _root;
        std::vector<SavedEnv> _saved;

        void set(const std::string &name, const std::string &value);

    public:
        TestEnvironment();
        TestEnvironment(const TestEnvironment &) = delete;
        TestEnvironment &operator=(const TestEnvironment &) = delete;
        ~TestEnvironment();

        fs::path root() const;
        fs::path musicDir() const;
        fs::path playlistsDir() const;
        fs::path dbPath() const;

        void setMusicDir(const fs::path &path);
        void setPlaylistsDir(const fs::path &path);
        void setDbPath(const fs::path &path);
};

#define CHECK_CLI_REJECTS(...)                                  \
    do                                                          \
    {                                                           \
        TestEnvironment environment;                            \
        const ProcessResult result = runCli({__VA_ARGS__});     \
        CHECK_MESSAGE(result.exitCode != 0, result.output);     \
    } while (false)
