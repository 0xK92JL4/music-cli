#pragma once

#include "db/Database.h"

// BEGIN on construction, ROLLBACK on destruction unless commit() was called.
// Anything that throws between the two undoes all its writes.
class Transaction
{
    private:
        Database &_db;
        bool _done;

    public:
        explicit Transaction(Database &db);
        ~Transaction();
        Transaction(const Transaction &) = delete;
        Transaction &operator=(const Transaction &) = delete;

        void commit();
};
