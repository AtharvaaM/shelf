#include "item.hpp"
#include <algorithm>

std::string_view book::type() const
{
    return "book";
}
int book::loanDays() const
{
    return 14;
}
int book::lateFee(int daysLate) const 
{ 
    return 2 * daysLate; 
}

std::string_view dvd::type() const 
{ 
    return "dvd"; 
}
int dvd::loanDays() const 
{ 
    return 7; 
}
int dvd::lateFee(int daysLate) const 
{ 
    return std::min(10 * daysLate, 100); 
}