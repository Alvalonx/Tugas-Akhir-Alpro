#pragma once
#include <QJsonArray>
#include "IBudgetRepository.h"
#include "JsonFileStore.h"

class JsonBudgetRepository : public IBudgetRepository {
public:
    explicit JsonBudgetRepository(const QString& path) : m_store(path) {}

    std::optional<Budget> find(const QString& month) const override {
        const auto budgets = m_store.read().value("budgets").toObject();
        if (!budgets.contains(month)) return std::nullopt;
        return fromJson(month, budgets.value(month).toObject());
    }

    bool save(const Budget& budget) override {
        auto root = m_store.read();
        auto budgets = root.value("budgets").toObject();
        budgets[budget.month] = toJson(budget);
        root["budgets"] = budgets;
        return m_store.write(root);
    }

private:
    static QJsonObject toJson(const Budget& b) {
        QJsonArray cats;
        for (const auto& c : b.categories)
            cats.append(QJsonObject{{"id", c.id}, {"name", c.name}, {"limit", c.limit}, {"iconKey", c.iconKey}});
        return {{"total", b.total}, {"categories", cats}};
    }

    static Budget fromJson(const QString& month, const QJsonObject& o) {
        Budget b;
        b.month = month;
        b.total = o.value("total").toInteger();
        for (const auto& v : o.value("categories").toArray()) {
            const auto c = v.toObject();
            b.categories.append({c.value("id").toString(), c.value("name").toString(),
                                 c.value("limit").toInteger(), c.value("iconKey").toString("other")});
        }
        return b;
    }

    JsonFileStore m_store;
};
