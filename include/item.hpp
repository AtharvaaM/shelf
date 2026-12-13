#pragma once
#include <string_view>
#include <string>
#include <utility>

class item
{
    private:
    std::string title_;

    public:
    virtual ~item() = default;
    explicit item(std::string title = "") : title_(std::move(title)) {}

    const std::string& title() const {return title_;}
    virtual std::string_view type() const = 0;
    virtual int loanDays() const = 0;
    virtual int lateFee(int daysLate) const = 0;
};

class book final : public item
{
    public:
    using item::item;
    std::string_view type() const override;
    int loanDays() const override;
    int lateFee(int daysLate) const override;
};

class dvd final : public item
{
    public:
    using item::item;
    std::string_view type() const override;
    int loanDays() const override;
    int lateFee(int daysLate) const override;
};