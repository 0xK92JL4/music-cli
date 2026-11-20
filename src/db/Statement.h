#pragma once

#include "db/Database.h"

#include <string>

struct sqlite3_stmt;

// RAII wrapper around one prepared statement. Parameters are 1-based, columns are 0-based.
class Statement
{
    private:
        sqlite3 *_db;
        sqlite3_stmt *_stmt;

        void check(int code) const;

    public:
        Statement(const Database &db, const std::string &sql);
        ~Statement();
        Statement(const Statement &) = delete;
        Statement &operator=(const Statement &) = delete;

        void bindInt(int index, int value);
        void bindText(int index, const std::string &value);
        void bindNull(int index);

        bool step(); // true if a row is available, false when done
        int columnInt(int column) const;
        std::string columnText(int column) const;
        bool columnIsNull(int column) const;
};
