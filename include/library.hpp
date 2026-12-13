#pragma once
#include "item.hpp"
#include <memory>
#include <string>
#include <optional>
#include <stdexcept>
#include <map>

struct loan
{
    std::string member;
    int day;
};

struct entry
{
    std::unique_ptr<item> Item;
    std::optional<loan> Loan;
};

class libraryError: public std::runtime_error
{
    public:
    libraryError(const std::string& message) : std::runtime_error(message) {}
};

class library
{
    public: 

    void add(int id, std::unique_ptr<item> Item);
    void remove(int id);
    int borrow(int id, const std::string& member, int day);
    int giveBack(int id, int day);
    const std::map<int, entry>& entries() const;

    private:

    entry& find(int id);
    std::map<int,entry> entries_;
};