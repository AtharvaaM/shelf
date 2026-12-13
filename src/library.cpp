#include "item.hpp"
#include "library.hpp"


entry& library::find(int id)
{
    if (!entries_.contains(id))
    {
        throw libraryError("no such item");
    }
    return entries_[id];
}

void library::add(int id, std::unique_ptr<item> Item)
{
    if (entries_.contains(id))
    {
        throw libraryError("duplicate id");
    }
    entries_[id] = entry{std::move(Item), std::nullopt};
}

void library::remove(int id)
{
    entry& e = find(id);
    if (e.Loan)
    {
        throw libraryError("item is borrowed");
    }
    entries_.erase(id);
}

int library::borrow(int id, const std::string& member, int day)
{
    entry& e = find(id);
    if (e.Loan)
    {
        throw libraryError("item is borrowed");
    }
    e.Loan = {member, day};
    return day+e.Item->loanDays();
}

int library::giveBack(int id, int day)
{
    entry& e = find(id);
    if (!e.Loan)
    {
        throw libraryError("item is not borrowed");
    }
    if (e.Loan->day > day)
    {
        throw libraryError("return day before borrow day");
    }
    int due_day = e.Loan->day+e.Item->loanDays();
    e.Loan = std::nullopt;
    return ((due_day > day) ? 0 : e.Item->lateFee(day-due_day));
    
}

const std::map<int, entry>& library::entries() const
{
    return entries_;
}

