#include "../include/Bookstore.hpp"


Bookstore::Bookstore():userstorage("userhead", "userbody"),
bookstorage("bookhead", "bookbody"),
financestorage("financehead", "financebody"),
logstorage("loghead", "logbody"),
accountmanager(userstorage),
bookmanager(bookstorage, accountmanager),
financemanager(financestorage, accountmanager),
logmanager(logstorage, accountmanager){}
