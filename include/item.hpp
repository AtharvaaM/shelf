#pragma once
#include <string_view>

class item
{
    public:
    virtual ~item() = default;

    virtual std::string_view type() const = 0;
    virtual int loanDays() const = 0;
    virtual int lateFee(int daysLate) const = 0;
};

class book final : public item
{
    public:
    std::string_view type() const override;
    int loanDays() const override;
    int lateFee(int daysLate) const override;
};

class dvd final : public item
{
    public:
    std::string_view type() const override;
    int loanDays() const override;
    int lateFee(int daysLate) const override;
};