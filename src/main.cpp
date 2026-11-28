#include <QApplication>
#include "mainwindow.h"
#include <QStandardPaths>
#include <QDebug>
#include "BudgetService.h"
#include "ExpenseService.h"
#include "JsonBudgetRepository.h"
#include "JsonExpenseRepository.h"
#include "ReportService.h"
using namespace std;

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);

    JsonBudgetRepository  budgetRepo(dir + "/budgets.json");
    JsonExpenseRepository expenseRepo(dir + "/expenses.json");

    BudgetService budgets(budgetRepo);
    ExpenseService::Rules rules;
    rules.push_back(std::make_unique<PositiveAmountRule>());
    rules.push_back(std::make_unique<CategoryLimitRule>());
    ExpenseService expenses(budgetRepo, expenseRepo, std::move(rules));
    ReportService  reports(budgetRepo, expenseRepo);

    const QString month = "2026-11";
    budgets.setMonthlyBudget(month, 5'000'000);
    auto food = budgets.addCategory(month, "Food", 2'000'000);
    if (food.ok()) {
        auto r = expenses.addExpense(food.value.id, 50'000, QDate(2026, 11, 28), "Lunch");
        qDebug() << (r.ok() ? "saved" : r.error);
    }
    if (auto s = reports.summary(month))
        qDebug() << "Remaining:" << s->remaining();
    return 0;
}