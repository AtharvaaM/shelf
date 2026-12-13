#include "library.hpp"

#include <iostream>
#include <memory>
#include <string>

int failures = 0;

void check(bool ok, const std::string& name)
{
    if (!ok)
    {
        std::cerr << "FAIL: " << name << '\n';
        ++failures;
    }
}

template <typename F>
void checkThrows(F f, const std::string& message, const std::string& name)
{
    try
    {
        f();
        check(false, name + " (nothing thrown)");
    }
    catch (const libraryError& e)
    {
        check(e.what() == message, name + " (got: " + e.what() + ")");
    }
}

void testItems()
{
    std::unique_ptr<item> b = std::make_unique<book>();
    check(b->type() == "book", "book type");
    check(b->loanDays() == 14, "book loan days");
    check(b->lateFee(0) == 0, "book no fee");
    check(b->lateFee(3) == 6, "book fee");
    check(b->lateFee(100) == 200, "book has no cap");

    std::unique_ptr<item> d = std::make_unique<dvd>();
    check(d->type() == "dvd", "dvd type");
    check(d->loanDays() == 7, "dvd loan days");
    check(d->lateFee(0) == 0, "dvd no fee");
    check(d->lateFee(9) == 90, "dvd below cap");
    check(d->lateFee(10) == 100, "dvd at cap");
    check(d->lateFee(11) == 100, "dvd above cap");
}

void testAddRemove()
{
    library lib;
    check(lib.entries().empty(), "starts empty");

    lib.add(2, std::make_unique<dvd>());
    lib.add(1, std::make_unique<book>());
    check(lib.entries().size() == 2, "two added");
    check(lib.entries().begin()->first == 1, "sorted by id");
    check(!lib.entries().at(1).Loan, "new item is available");

    checkThrows([&] { lib.add(1, std::make_unique<dvd>()); }, "duplicate id", "duplicate add");
    check(lib.entries().at(1).Item->type() == "book", "duplicate keeps original");

    lib.remove(1);
    check(!lib.entries().contains(1), "removed");
    checkThrows([&] { lib.remove(1); }, "no such item", "remove twice");

    lib.add(1, std::make_unique<book>());
    check(lib.entries().contains(1), "id can be reused");
}

void testBorrow()
{
    library lib;
    lib.add(1, std::make_unique<book>());
    lib.add(2, std::make_unique<dvd>());

    checkThrows([&] { lib.borrow(9, "asha", 10); }, "no such item", "borrow missing");
    check(lib.borrow(1, "asha", 10) == 24, "book due day");
    check(lib.borrow(2, "ravi", 10) == 17, "dvd due day");

    const auto& info = lib.entries().at(1).Loan;
    check(info && info->member == "asha" && info->day == 10, "loan stored");

    checkThrows([&] { lib.borrow(1, "ravi", 11); }, "item is borrowed", "borrow twice");
    check(lib.entries().at(1).Loan->member == "asha", "failed borrow keeps loan");
    checkThrows([&] { lib.remove(1); }, "item is borrowed", "remove borrowed");
    check(lib.entries().contains(1), "borrowed item still there");
}

void testGiveBack()
{
    library lib;
    lib.add(1, std::make_unique<book>());
    lib.add(2, std::make_unique<dvd>());

    checkThrows([&] { lib.giveBack(9, 10); }, "no such item", "return missing");
    checkThrows([&] { lib.giveBack(1, 10); }, "item is not borrowed", "return available");

    lib.borrow(1, "asha", 10);
    checkThrows([&] { lib.giveBack(1, 9); }, "return day before borrow day", "early day");
    check(lib.entries().at(1).Loan.has_value(), "failed return keeps loan");

    check(lib.giveBack(1, 10) == 0, "same day return");
    check(!lib.entries().at(1).Loan, "loan cleared");
    checkThrows([&] { lib.giveBack(1, 11); }, "item is not borrowed", "return twice");
}

void testFees()
{
    library lib;
    lib.add(1, std::make_unique<book>());
    lib.add(2, std::make_unique<book>());
    lib.add(3, std::make_unique<dvd>());

    lib.borrow(1, "asha", 10);
    check(lib.giveBack(1, 24) == 0, "return on due day");

    lib.borrow(2, "asha", 10);
    check(lib.giveBack(2, 27) == 6, "book late fee");

    lib.borrow(3, "ravi", 10);
    check(lib.giveBack(3, 40) == 100, "dvd capped fee");
}

int main()
{
    testItems();
    testAddRemove();
    testBorrow();
    testGiveBack();
    testFees();

    if (failures == 0)
    {
        std::cout << "All tests passed\n";
    }
    return failures == 0 ? 0 : 1;
}