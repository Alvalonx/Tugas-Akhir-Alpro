#include "mainWindow.h"

#include "ui_mainWindow.h"
#include "ui_homePage.h"
#include "ui_budgetPage.h"
#include "ui_transactionPage.h"
#include "ui_addExpensePage.h"

#include <QDate>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , homeUi(new Ui::HomePage)
    , budgetUi(new Ui::BudgetPage)
    , transactionsUi(new Ui::TransactionsPage)
    , addExpenseUi(new Ui::AddExpensePage)
{
    ui->setupUi(this);

    homePageWidget = new QWidget(this);
    homeUi->setupUi(homePageWidget);

    budgetPageWidget = new QWidget(this);
    budgetUi->setupUi(budgetPageWidget);

    transactionsPageWidget = new QWidget(this);
    transactionsUi->setupUi(transactionsPageWidget);

    addExpensePageWidget = new QWidget(this);
    addExpenseUi->setupUi(addExpensePageWidget);

    ui->stackedWidget->addWidget(homePageWidget);         
    ui->stackedWidget->addWidget(budgetPageWidget);       
    ui->stackedWidget->addWidget(transactionsPageWidget); 
    ui->stackedWidget->addWidget(addExpensePageWidget);   

    addExpenseUi->inputDate->setDate(QDate::currentDate());

    connect(ui->btnNavHome, &QPushButton::clicked, this, [this]() { goToPage(0); });
    connect(ui->btnNavBudget, &QPushButton::clicked, this, [this]() { goToPage(1); });
    connect(ui->btnNavTransactions, &QPushButton::clicked, this, [this]() { goToPage(2); });

    connect(homeUi->btnViewAll, &QPushButton::clicked, this, [this]() {
        ui->btnNavBudget->setChecked(true);
        goToPage(1);
    });

    auto openAddPage = [this]() {
        previousPageIndex = ui->stackedWidget->currentIndex();
        goToPage(3);
    };
    connect(homeUi->btnAddHome, &QPushButton::clicked, this, openAddPage);
    connect(budgetUi->btnAddBudget, &QPushButton::clicked, this, openAddPage);
    connect(transactionsUi->btnAddTransactions, &QPushButton::clicked, this, openAddPage);

    connect(addExpenseUi->btnBack, &QPushButton::clicked, this, [this]() {
        goToPage(previousPageIndex);
    });
    connect(addExpenseUi->btnSave, &QPushButton::clicked, this, [this]() {
        goToPage(previousPageIndex);
    });
}

MainWindow::~MainWindow()
{
    delete addExpenseUi;
    delete transactionsUi;
    delete budgetUi;
    delete homeUi;
    delete ui;
}

void MainWindow::goToPage(int index)
{
    ui->stackedWidget->setCurrentIndex(index);
}