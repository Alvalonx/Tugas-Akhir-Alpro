#pragma once
#include <QDate>
#include <QHash>
#include <QList>
#include <QString>

using Money = qint64;

struct Category {
    QString id;
    QString name;
    Money limit = 0;
    QString iconKey = "other";
};

struct Budget {
    QString month;      
    Money total = 0;
    QList<Category> categories;  

    Money allocated() const {
        Money sum = 0;
        for (const auto& c : categories) sum += c.limit;
        return sum;
    }
    Money unallocated() const { return total - allocated(); }

    const Category* findCategory(const QString& id) const {
        for (const auto& c : categories)
            if (c.id == id) return &c;
        return nullptr;
    }
};

struct Expense {
    QString id;
    QString categoryId;
    QString name;
    Money amount = 0;
    QDate date;
    QString note;
};

inline QString monthKey(const QDate& d) { return d.toString("yyyy-MM"); }

inline QHash<QString, Money> spentByCategory(const QList<Expense>& list) {
    QHash<QString, Money> out;
    for (const auto& e : list) out[e.categoryId] += e.amount;
    return out;
}
