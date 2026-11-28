#pragma once
#include "Models.h"
#include "Result.h"

// Open/Closed: add new rules (daily limit, no future dates, ...) without touching ExpenseService.
class IExpenseRule {
public:
    virtual ~IExpenseRule() = default;
    virtual Status validate(const Category& category, Money spentSoFar,
                            const Expense& expense) const = 0;
};

class PositiveAmountRule : public IExpenseRule {
public:
    Status validate(const Category&, Money, const Expense& e) const override {
        return e.amount > 0 ? Status::success() : Status::failure("Amount must be greater than 0.");
    }
};

class CategoryLimitRule : public IExpenseRule {
public:
    Status validate(const Category& c, Money spent, const Expense& e) const override {
        return spent + e.amount <= c.limit
                   ? Status::success()
                   : Status::failure("This expense exceeds the category's budget.");
    }
};
