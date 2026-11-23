#pragma once

#include <atomic>
#include <chrono>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <system_error>

namespace TestSupport
{
    class TempDir
    {
        private:
            std::filesystem::path _path;

            static std::filesystem::path create()
            {
                static std::atomic<unsigned long long> sequence{0};
                const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
                const std::filesystem::path base = std::filesystem::temp_directory_path();

                for (unsigned int attempt = 0; attempt < 100; ++attempt)
                {
                    const std::string name = "music-cli-tests-" + std::to_string(now) + "-" +
                                             std::to_string(sequence.fetch_add(1));
                    const std::filesystem::path candidate = base / name;
                    std::error_code error;

                    if (std::filesystem::create_directory(candidate, error))
                    {
                        return candidate;
                    }
                    if (error && error != std::errc::file_exists)
                    {
                        throw std::runtime_error("cannot create temporary test directory: " + error.message());
                    }
                }
                throw std::runtime_error("cannot allocate a unique temporary test directory");
            }

        public:
            TempDir()
                : _path(create())
            {
            }

            ~TempDir()
            {
                std::error_code error;
                std::filesystem::remove_all(_path, error);
            }

            TempDir(const TempDir &) = delete;
            TempDir &operator=(const TempDir &) = delete;

            const std::filesystem::path &path() const
            {
                return _path;
            }
    };
}
