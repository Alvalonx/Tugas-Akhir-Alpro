#pragma once
#include <optional>
#include "Models.h"

class IBudgetRepository {
public:
    virtual ~IBudgetRepository() = default;
    virtual std::optional<Budget> find(const QString& month) const = 0;
    virtual bool save(const Budget& budget) = 0;   // insert or update
};
