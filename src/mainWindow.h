#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
class HomePage;
class BudgetPage;
class TransactionsPage;
class AddExpensePage;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    void goToPage(int index);

    Ui::MainWindow *ui;
    Ui::HomePage *homeUi;
    Ui::BudgetPage *budgetUi;
    Ui::TransactionsPage *transactionsUi;
    Ui::AddExpensePage *addExpenseUi;

    QWidget *homePageWidget;
    QWidget *budgetPageWidget;
    QWidget *transactionsPageWidget;
    QWidget *addExpensePageWidget;

    int previousPageIndex = 0;
};

#endif 