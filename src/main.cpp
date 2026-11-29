#include <QApplication>
#include <QStandardPaths>
#include <memory>

#include "mainWindow.h"
#include "BudgetService.h"
#include "ExpenseRules.h"
#include "ExpenseService.h"
#include "JsonBudgetRepository.h"
#include "JsonExpenseRepository.h"
#include "ReportService.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("Money Tracker");

    const QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);

    JsonBudgetRepository budgetRepo(dataDir + "/budgets.json");
    JsonExpenseRepository expenseRepo(dataDir + "/expenses.json");

    BudgetService budgets(budgetRepo);

    ExpenseService::Rules rules;
    rules.push_back(std::make_unique<PositiveAmountRule>());
    rules.push_back(std::make_unique<CategoryLimitRule>());
    ExpenseService expenses(budgetRepo, expenseRepo, std::move(rules));

    ReportService reports(budgetRepo, expenseRepo);

    MainWindow window(budgets, expenses, reports);
    window.show();

    return app.exec();
}