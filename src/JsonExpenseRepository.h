#pragma once
#include <QJsonArray>
#include "IExpenseRepository.h"
#include "JsonFileStore.h"

class JsonExpenseRepository : public IExpenseRepository {
public:
    explicit JsonExpenseRepository(const QString& path) : m_store(path) {}

    bool add(const Expense& e) override {
        auto root = m_store.read();
        auto arr = root.value("expenses").toArray();
        arr.append(QJsonObject{{"id", e.id},
                               {"categoryId", e.categoryId},
                               {"amount", e.amount},
                               {"date", e.date.toString(Qt::ISODate)},
                               {"note", e.note}});
        root["expenses"] = arr;
        return m_store.write(root);
    }

    QList<Expense> findByDate(const QDate& date) const override {
        return filter([&](const Expense& e) { return e.date == date; });
    }

    QList<Expense> findByMonth(const QString& month) const override {
        return filter([&](const Expense& e) { return monthKey(e.date) == month; });
    }

private:
    template <typename Pred>
    QList<Expense> filter(Pred pred) const {
        QList<Expense> out;
        for (const auto& v : m_store.read().value("expenses").toArray()) {
            const auto o = v.toObject();
            Expense e{o.value("id").toString(), o.value("categoryId").toString(),
                      o.value("amount").toInteger(),
                      QDate::fromString(o.value("date").toString(), Qt::ISODate),
                      o.value("note").toString()};
            if (pred(e)) out.append(e);
        }
        return out;
    }

    JsonFileStore m_store;
};
