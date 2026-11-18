#include <iostream>
#include <sqlite3.h>

int main()
{
    std::cout << "Music CLI" << '\n';
    std::cout << "SQLite version: "
              << sqlite3_libversion() << '\n';

    return 0;
}
