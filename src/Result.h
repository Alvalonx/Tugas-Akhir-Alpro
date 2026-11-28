#pragma once
#include <QString>
#include <utility>

struct Status {
    QString error;
    bool ok() const { return error.isEmpty(); }
    static Status success() { return {}; }
    static Status failure(QString e) { return {std::move(e)}; }
};

template <typename T>
struct Result {
    T value{};
    QString error;
    bool ok() const { return error.isEmpty(); }
    static Result success(T v) { return {std::move(v), {}}; }
    static Result failure(QString e) { return {T{}, std::move(e)}; }
};
