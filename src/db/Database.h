#pragma once

#include <string>

struct sqlite3;

// RAII wrapper around one SQLite connection. Creates the file, its folder and the schema if missing.
class Database
{
    private:
        sqlite3 *_handle;

        void createSchema();

    public:
        explicit Database(const std::string &path);
        ~Database();
        Database(const Database &) = delete;
        Database &operator=(const Database &) = delete;

        sqlite3 *handle() const;
        std::string lastError() const;
        void exec(const std::string &sql);
        int changes() const;
        long long lastInsertId() const;
        void close();
};
