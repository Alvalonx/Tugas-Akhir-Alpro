#pragma once
#include <QUuid>
#include "IBudgetRepository.h"
#include "Result.h"

class BudgetService {
public:
    explicit BudgetService(IBudgetRepository& repo) : m_repo(repo) {}

    Status setMonthlyBudget(const QString& month, Money total) {
        if (total <= 0) 
            return Status::failure("Budget must be greater than 0.");
        Budget b = m_repo.find(month).value_or(Budget{month, 0, {}});
        if (total < b.allocated())
            return Status::failure("Budget is lower than the amount already allocated to categories.");
        b.total = total;
        return persist(b);
    }

    Result<Category> addCategory(const QString& month, const QString& name, Money limit, const QString& iconKey = "other") {
        auto budget = m_repo.find(month);
        if (!budget) 
            return Result<Category>::failure("Set the monthly budget first.");
        const QString trimmed = name.trimmed();
        if (trimmed.isEmpty()) 
            return Result<Category>::failure("Category name is empty.");
        if (limit <= 0) 
            return Result<Category>::failure("Category limit must be greater than 0.");
        for (const auto& c : budget->categories)
            if (c.name.compare(trimmed, Qt::CaseInsensitive) == 0)
                return Result<Category>::failure("Category already exists.");
        if (limit > budget->unallocated())
            return Result<Category>::failure("Limit exceeds the unallocated budget.");

        Category c{QUuid::createUuid().toString(QUuid::WithoutBraces), trimmed, limit, iconKey.isEmpty() ? QString("other") : iconKey};
        budget->categories.append(c);
        const auto s = persist(*budget);
        return s.ok() ? Result<Category>::success(c) : Result<Category>::failure(s.error);
    }

    Status updateCategoryLimit(const QString& month, const QString& categoryId, Money newLimit) {
        auto budget = m_repo.find(month);
        if (!budget) 
            return Status::failure("Budget not found.");
        if (newLimit <= 0) 
            return Status::failure("Limit must be greater than 0.");
        for (auto& c : budget->categories) {
            if (c.id != categoryId) continue;
            if (budget->allocated() - c.limit + newLimit > budget->total)
                return Status::failure("New limit exceeds the monthly budget.");
            c.limit = newLimit;
            return persist(*budget);
        }
        return Status::failure("Category not found.");
    }

    std::optional<Budget> budgetFor(const QString& month) const { return m_repo.find(month); }

private:
    Status persist(const Budget& b) {
        return m_repo.save(b) ? Status::success() : Status::failure("Failed to save data.");
    }
    IBudgetRepository& m_repo;
};
