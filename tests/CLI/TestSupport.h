#pragma once

#include <cstdlib>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

#include <doctest/doctest.h>

#include <cerrno>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>

#ifndef MUSIC_CLI_TEST_BIN
#error "MUSIC_CLI_TEST_BIN must be defined"
#endif

namespace fs = std::filesystem;

struct ProcessResult
{
    int exitCode;
    std::string output;
};

inline ProcessResult runCli(const std::vector<std::string> &args)
{
    int pipes[2];

    if (pipe(pipes) == -1)
        throw std::runtime_error("pipe failed");

    pid_t pid = fork();

    if (pid == -1)
    {
        close(pipes[0]);
        close(pipes[1]);
        throw std::runtime_error("fork failed");
    }

    if (pid == 0)
    {
        close(pipes[0]);
        dup2(pipes[1], STDOUT_FILENO);
        dup2(pipes[1], STDERR_FILENO);
        close(pipes[1]);

        const std::string executable = MUSIC_CLI_TEST_BIN;

        std::vector<char *> argv;
        argv.push_back(const_cast<char *>(executable.c_str()));

        for (const std::string &arg : args)
            argv.push_back(const_cast<char *>(arg.c_str()));

        argv.push_back(nullptr);

        execv(executable.c_str(), argv.data());
        _exit(127);
    }

    close(pipes[1]);

    ProcessResult result{};

    char buffer[4096];
    ssize_t bytesRead;

    while (true)
    {
        bytesRead = read(pipes[0], buffer, sizeof(buffer));

        if (bytesRead > 0)
            result.output.append(buffer, bytesRead);
        else if (bytesRead == -1 && errno == EINTR)
            continue;
        else
            break;
    }

    close(pipes[0]);

    int status;
    while (waitpid(pid, &status, 0) == -1)
    {
        if (errno != EINTR)
            throw std::runtime_error("waitpid failed");
    }

    if (WIFEXITED(status))
        result.exitCode = WEXITSTATUS(status);
    else if (WIFSIGNALED(status))
        result.exitCode = 128 + WTERMSIG(status);
    else
        result.exitCode = 255;

    return result;
}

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

        void set(const std::string &name, const std::string &value)
        {
            const char *oldValue = std::getenv(name.c_str());

            _saved.push_back({
                name,
                oldValue ? oldValue : "",
                oldValue != nullptr
            });

            if (setenv(name.c_str(), value.c_str(), 1) != 0)
                throw std::runtime_error("setenv failed: " + name);
        }

    public:
        TestEnvironment()
        {
            char pattern[] = "/tmp/music-cli-test-XXXXXX";
            char *directory = mkdtemp(pattern);

            if (directory == nullptr)
                throw std::runtime_error("mkdtemp failed");

            _root = directory;

            fs::create_directories(_root / "music");
            fs::create_directories(_root / "playlists");

            set("MUSIC_CLI_MUSIC_DIR", (_root / "music").string());
            set("MUSIC_CLI_PLAYLISTS_DIR", (_root / "playlists").string());
            set("MUSIC_CLI_DB_PATH", (_root / "music.db").string());

            set("MUSIC_CLI_NOTIFY", "/usr/bin/echo");
            set("MUSIC_CLI_TERMINAL", "/usr/bin/echo");
        }

        TestEnvironment(const TestEnvironment &) = delete;
        TestEnvironment &operator=(const TestEnvironment &) = delete;

        ~TestEnvironment()
        {
            for (auto it = _saved.rbegin(); it != _saved.rend(); ++it)
            {
                if (it->existed)
                    setenv(it->name.c_str(), it->value.c_str(), 1);
                else
                    unsetenv(it->name.c_str());
            }

            std::error_code error;
            fs::remove_all(_root, error);
        }

        fs::path root() const         { return _root;               }
        fs::path musicDir() const     { return _root / "music";     }
        fs::path playlistsDir() const { return _root / "playlists"; }
        fs::path dbPath() const       { return _root / "music.db";  }

        void setMusicDir(const fs::path &path)     { set("MUSIC_CLI_MUSIC_DIR", path.string());     }
        void setPlaylistsDir(const fs::path &path) { set("MUSIC_CLI_PLAYLISTS_DIR", path.string()); }
        void setDbPath(const fs::path &path)       { set("MUSIC_CLI_DB_PATH", path.string());       }
};

#define CHECK_CLI_REJECTS(...)                              \
    do                                                      \
    {                                                       \
        TestEnvironment environment;                        \
        const ProcessResult result = runCli({__VA_ARGS__}); \
        CHECK_MESSAGE(result.exitCode != 0, result.output); \
    } while (false)
