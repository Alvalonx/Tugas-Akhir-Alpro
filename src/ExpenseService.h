#pragma once
#include <memory>
#include <vector>
#include <QUuid>
#include "ExpenseRules.h"
#include "IBudgetRepository.h"
#include "IExpenseRepository.h"
#include "Result.h"

class ExpenseService {
public:
    using Rules = std::vector<std::unique_ptr<IExpenseRule>>;

    ExpenseService(IBudgetRepository& budgets, IExpenseRepository& expenses, Rules rules)
        : m_budgets(budgets), m_expenses(expenses), m_rules(std::move(rules)) {}

    Result<Expense> addExpense(const QString& categoryId, const QString& name, Money amount, const QDate& date, const QString& note = {}) {
        if (!date.isValid()) 
            return Result<Expense>::failure("Invalid date.");
        const QString trimmedName = name.trimmed();
        if (trimmedName.isEmpty())
            return Result<Expense>::failure("Expense name is empty.");
        const QString month = monthKey(date);

        auto budget = m_budgets.find(month);
        if (!budget) 
            return Result<Expense>::failure("No budget set for that month.");
        const Category* cat = budget->findCategory(categoryId);
        if (!cat) 
            return Result<Expense>::failure("Category not found.");

        Expense e{QUuid::createUuid().toString(QUuid::WithoutBraces), categoryId, trimmedName, amount, date, note};
        const Money spent = spentByCategory(m_expenses.findByMonth(month)).value(categoryId, 0);

        for (const auto& rule : m_rules) {
            const auto s = rule->validate(*cat, spent, e);
            if (!s.ok()) return Result<Expense>::failure(s.error);
        }
        if (!m_expenses.add(e)) return Result<Expense>::failure("Failed to save data.");
        return Result<Expense>::success(e);
    }

    QList<Expense> historyByDate(const QDate& date) const { return m_expenses.findByDate(date); }
    QList<Expense> historyByMonth(const QString& month) const { return m_expenses.findByMonth(month); }

    QList<Expense> historyByDateRange(const QDate& start, const QDate& end) const {
        QList<Expense> out;
        if (!start.isValid() || !end.isValid() || start > end) return out;

        QDate cursor(start.year(), start.month(), 1);
        const QDate lastMonth(end.year(), end.month(), 1);
        while (cursor <= lastMonth) {
            const auto monthly = m_expenses.findByMonth(monthKey(cursor));
            for (const auto& e : monthly) {
                if (e.date >= start && e.date <= end) {
                    out.append(e);
                }
            }
            cursor = cursor.addMonths(1);
        }
        return out;
    }

private:
    IBudgetRepository& m_budgets;
    IExpenseRepository& m_expenses;
    Rules m_rules;
};
