#include "db/Transaction.h"

Transaction::Transaction(Database &db)
    : _db(db)
    , _done(false)
{
    _db.exec("BEGIN");
}

Transaction::~Transaction()
{
    if (_done)
    {
        return;
    }
    try
    {
        _db.exec("ROLLBACK");
    }
    catch (...)
    {
        // a destructor must not throw, and the connection is already unusable
    }
}

void Transaction::commit()
{
    _db.exec("COMMIT");
    _done = true;
}
