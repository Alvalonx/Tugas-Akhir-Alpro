#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QDate>
#include <QLineEdit>
#include <QComboBox>

#include "customWidgets.h"
#include "BudgetService.h"
#include "ExpenseService.h"
#include "ReportService.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
class HomePage;
class BudgetPage;
class ExpensesPage;
class NewExpensesPage;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(BudgetService &budgets,
                        ExpenseService &expenses,
                        ReportService &reports,
                        QWidget *parent = nullptr);
    ~MainWindow();

private:
    // Setup & Refresh UI
    void setupNavigation();
    void setupBudgetSubPages();
    void refreshAllUI(bool animateCharts = true);
    void refreshCategoryPage(int pageIndex);
    void rebuildPaginationButtons();
    void refreshExpensesList(const QDate &filterDate);
    void updateCalendarHighlights();
    void populateExpenseCategoriesForDate(const QDate &date);

    // Helpers
    QString currentMonthKey() const;
    QString formatRupiah(qint64 value) const;
    qint64 parseAmount(const QString &raw) const;

    BudgetService &m_budgets;
    ExpenseService &m_expenses;
    ReportService &m_reports;

    Ui::MainWindow *ui;
    Ui::HomePage *homeUi;
    Ui::BudgetPage *budgetUi;
    Ui::ExpensesPage *expensesUi;
    Ui::NewExpensesPage *newExpensesUi;

    AnimatedStackedWidget *mainStack;
    AnimatedStackedWidget *budgetLeftStack;
    AnimatedStackedWidget *budgetRightStack;

    DonutChartWidget *homeDonut;
    DonutChartWidget *budgetDonut;

    QLineEdit *inputEditTotalBudget;
    QLineEdit *inputNewCatName;
    QLineEdit *inputNewCatAmount;
    QComboBox *comboNewCatIcon;

    int currentCategoryPage = 0;
};

#endif // MAINWINDOW_H
