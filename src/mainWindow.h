#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QDate>
#include <QLineEdit>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QCalendarWidget>
#include <QVBoxLayout>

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
    void setupHomeSubPages();
    void setupBudgetSubPages();
    void refreshAllUI(bool animateCharts = true);
    void refreshHomePeriodList();
    void updateHomePeriodCalendarHighlights();
    void refreshBudgetCategoriesList();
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
    AnimatedStackedWidget *homeRightStack;
    AnimatedStackedWidget *budgetLeftStack;
    AnimatedStackedWidget *budgetRightStack;

    HorizontalProgressBarWidget *homeMonthlyBar;
    HorizontalProgressBarWidget *dailyExpenseBar;
    DonutChartWidget *budgetDonut;

    // Homepage right card widgets
    QLabel *lblHomePeriodRange;
    QLabel *lblHomePeriodTotal;
    QPushButton *btnSelectPeriod;
    QVBoxLayout *homeExpensesItemsLayout;
    QCalendarWidget *homePeriodCalendar;

    // Budget subpage widgets
    QLabel *lblBudgetTotalExact;
    QLabel *lblBudgetSpentExact;
    QLabel *lblBudgetRemainingExact;
    QLineEdit *inputEditTotalBudget;
    QVBoxLayout *budgetCatItemsLayout;
    QLineEdit *inputNewCatName;
    QLineEdit *inputNewCatAmount;
    QComboBox *comboNewCatIcon;

    // Period & pending expense date state
    QDate m_periodStart;
    QDate m_periodEnd;
    QDate m_tempRangeStart;
    QDate m_tempRangeEnd;
    int m_rangeClickStep = 0;
    QDate m_pendingExpenseDate;
};

#endif // MAINWINDOW_H