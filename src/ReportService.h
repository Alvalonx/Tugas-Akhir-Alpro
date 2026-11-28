#pragma once
#include "IBudgetRepository.h"
#include "IExpenseRepository.h"

struct CategoryStatus {
    Category category;
    Money    spent = 0;
    Money    remaining() const { return category.limit - spent; }
};

struct MonthSummary {
    Budget                budget;
    QList<CategoryStatus> categories;
    Money                 totalSpent = 0;
    Money                 remaining() const { return budget.total - totalSpent; }
};

// Read-only queries for the UI (budget vs. spent). Kept apart from the write use cases.
class ReportService {
public:
    ReportService(const IBudgetRepository& b, const IExpenseRepository& e)
        : m_budgets(b), m_expenses(e) {}

    std::optional<MonthSummary> summary(const QString& month) const {
        auto budget = m_budgets.find(month);
        if (!budget) return std::nullopt;

        const auto spent = spentByCategory(m_expenses.findByMonth(month));
        MonthSummary s;
        s.budget = *budget;
        for (const auto& c : budget->categories) {
            const Money sp = spent.value(c.id, 0);
            s.categories.append({c, sp});
            s.totalSpent += sp;
        }
        return s;
    }

private:
    const IBudgetRepository&  m_budgets;
    const IExpenseRepository& m_expenses;
};
