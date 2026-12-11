#include "Quote.h"

double Bulk_quote::net_price (std::size_t n) const
{
    if (n >= quantity)
        return n * (1 - discount) * price;
    return n * price;
}

double Limit_quote::net_price (std::size_t n) const
{
    if (n <= quantity)
        return n * (1 - discount) * price;
    return quantity * (1 - discount) * price + (n - quantity) * price;
}

