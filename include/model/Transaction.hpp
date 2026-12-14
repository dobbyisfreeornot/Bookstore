#ifndef TRANSACTION_HPP
#define TRANSACTION_HPP

enum Transactiontype {
    in,
    out
};

struct Tranaction {
    Transactiontype type;
    long long amount;
};

#endif
