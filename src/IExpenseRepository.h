#pragma once
#include "Models.h"

class IExpenseRepository {
public:
    virtual ~IExpenseRepository() = default;
    virtual bool add(const Expense& expense) = 0;
    virtual QList<Expense> findByDate(const QDate& date) const = 0;
    virtual QList<Expense> findByMonth(const QString& month) const = 0;
};
