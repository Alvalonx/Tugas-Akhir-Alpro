#include "mainWindow.h"

#include "ui_mainWindow.h"
#include "ui_homePage.h"
#include "ui_budgetPage.h"
#include "ui_expensePage.h"
#include "ui_newExpensePage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QLabel>
#include <QPushButton>
#include <QLocale>
#include <QtMath>
#include <QRegularExpression>
#include <QTextCharFormat>
#include <QMessageBox>
#include <QSet>

MainWindow::MainWindow(BudgetService &budgets,
                       ExpenseService &expenses,
                       ReportService &reports,
                       QWidget *parent)
    : QMainWindow(parent)
    , m_budgets(budgets)
    , m_expenses(expenses)
    , m_reports(reports)
    , ui(new Ui::MainWindow)
    , homeUi(new Ui::HomePage)
    , budgetUi(new Ui::BudgetPage)
    , expensesUi(new Ui::ExpensesPage)
    , newExpensesUi(new Ui::NewExpensesPage)
{
    ui->setupUi(this);

    QDate today = QDate::currentDate();
    m_periodStart = today;
    m_periodEnd = today;
    m_tempRangeStart = today;
    m_tempRangeEnd = today;
    m_pendingExpenseDate = today;

    // Setup Page Containers
    auto *homeWidget = new QWidget(this);
    homeUi->setupUi(homeWidget);

    auto *budgetWidget = new QWidget(this);
    budgetUi->setupUi(budgetWidget);

    auto *expensesWidget = new QWidget(this);
    expensesUi->setupUi(expensesWidget);

    auto *newExpensesWidget = new QWidget(this);
    newExpensesUi->setupUi(newExpensesWidget);

    mainStack = new AnimatedStackedWidget(this);
    mainStack->addWidget(homeWidget);        // 0: Homepage
    mainStack->addWidget(budgetWidget);      // 1: Budget
    mainStack->addWidget(expensesWidget);    // 2: Expenses
    mainStack->addWidget(newExpensesWidget); // 3: New Expense
    ui->mainStackLayout->addWidget(mainStack);

    // Custom Progress Bars
    homeMonthlyBar = new HorizontalProgressBarWidget(homeUi->homeReportCard);
    homeUi->homeMonthlyBarLayout->addWidget(homeMonthlyBar);

    dailyExpenseBar = new HorizontalProgressBarWidget(expensesUi->dailyReportCard);
    expensesUi->dailyExpenseBarLayout->addWidget(dailyExpenseBar);

    // Efek Soft Shadow
    applySoftShadow(ui->sidebarFrame, 24, 4);
    applySoftShadow(ui->lblPageBadge, 14, 2);
    applySoftShadow(ui->lblBottomQuote, 14, 2);
    applySoftShadow(homeUi->homeReportCard, 26, 6);
    applySoftShadow(homeUi->homeCategoryCard, 26, 6);
    applySoftShadow(homeUi->homeRightCard, 26, 6);
    applySoftShadow(budgetUi->budgetLeftCard, 26, 6);
    applySoftShadow(budgetUi->budgetRightCard, 26, 6);
    applySoftShadow(budgetUi->btnBudgetEdit, 16, 4);
    applySoftShadow(expensesUi->datesCard, 26, 6);
    applySoftShadow(expensesUi->dailyReportCard, 26, 6);
    applySoftShadow(expensesUi->expensesListCard, 26, 6);
    applySoftShadow(expensesUi->btnNewExpense, 16, 4);
    applySoftShadow(newExpensesUi->newExpenseCard, 26, 6);
    applySoftShadow(newExpensesUi->btnNewExpSave, 16, 4);

    setupNavigation();
    setupHomeSubPages();
    setupBudgetSubPages();

    // Events Halaman Expenses & New Expense
    expensesUi->calendarExpenses->setSelectedDate(today);

    connect(expensesUi->calendarExpenses, &QCalendarWidget::clicked, this, [this](const QDate &date) {
        updateCalendarHighlights();
        refreshExpensesList(date);
    });

    connect(expensesUi->calendarExpenses, &QCalendarWidget::selectionChanged, this, [this]() {
        updateCalendarHighlights();
    });

    connect(expensesUi->calendarExpenses, &QCalendarWidget::currentPageChanged, this, [this](int, int) {
        updateCalendarHighlights();
    });

    connect(expensesUi->btnNewExpense, &QPushButton::clicked, this, [this]() {
        m_pendingExpenseDate = expensesUi->calendarExpenses->selectedDate();
        if (!m_pendingExpenseDate.isValid()) {
            m_pendingExpenseDate = QDate::currentDate();
        }
        populateExpenseCategoriesForDate(m_pendingExpenseDate);
        ui->lblPageBadge->setText("NEW EXPENSE");
        mainStack->slideToIndex(3);
    });

    connect(newExpensesUi->btnNewExpBack, &QPushButton::clicked, this, [this]() {
        ui->lblPageBadge->setText("EXPENSES");
        mainStack->slideToIndex(2);
    });

    connect(newExpensesUi->btnNewExpSave, &QPushButton::clicked, this, [this]() {
        QString name = newExpensesUi->inputExpName->text().trimmed();
        qint64 amt = parseAmount(newExpensesUi->inputExpAmount->text());
        QString categoryId = newExpensesUi->comboExpCategory->currentData().toString();
        QDate dt = m_pendingExpenseDate.isValid() ? m_pendingExpenseDate : QDate::currentDate();

        auto result = m_expenses.addExpense(categoryId, name, amt, dt, QString());
        if (!result.ok()) {
            QMessageBox::warning(this, "Cannot Add Expense", result.error);
            return;
        }

        newExpensesUi->inputExpName->clear();
        newExpensesUi->inputExpAmount->clear();

        expensesUi->calendarExpenses->setSelectedDate(dt);
        refreshAllUI(true);

        ui->lblPageBadge->setText("EXPENSES");
        mainStack->slideToIndex(2);
    });

    refreshAllUI(true);
}

MainWindow::~MainWindow()
{
    delete newExpensesUi;
    delete expensesUi;
    delete budgetUi;
    delete homeUi;
    delete ui;
}

void MainWindow::populateExpenseCategoriesForDate(const QDate &date)
{
    newExpensesUi->comboExpCategory->clear();
    auto budget = m_budgets.budgetFor(monthKey(date));
    if (!budget) return;

    for (const auto &c : budget->categories) {
        newExpensesUi->comboExpCategory->addItem(
            createVectorIcon(c.iconKey, QColor("#21334E"), 20),
            c.name,
            c.id
        );
    }
}

// ============================================================================
// Navigasi & Sub-Pages
// ============================================================================
void MainWindow::setupNavigation()
{
    auto updateNavIcons = [this](int activeIdx) {
        ui->btnNavHome->setIcon(createVectorIcon("home", activeIdx == 0 ? Qt::white : QColor("#21334E"), 30));
        ui->btnNavHome->setIconSize(QSize(30, 30));
        ui->btnNavBudget->setIcon(createVectorIcon("wallet", activeIdx == 1 ? Qt::white : QColor("#21334E"), 30));
        ui->btnNavBudget->setIconSize(QSize(30, 30));
        ui->btnNavExpenses->setIcon(createVectorIcon("expense", activeIdx == 2 ? Qt::white : QColor("#21334E"), 30));
        ui->btnNavExpenses->setIconSize(QSize(30, 30));
    };

    updateNavIcons(0);

    connect(ui->btnNavHome, &QPushButton::clicked, this, [=]() {
        updateNavIcons(0);
        ui->lblPageBadge->setText("HOMEPAGE");
        ui->lblBottomQuote->setText("Manage your money !");
        ui->lblBottomStatus->setText("Hello User!");
        homeRightStack->setCurrentIndex(0);
        mainStack->slideToIndex(0);
        homeMonthlyBar->replayAnimation();
    });

    connect(ui->btnNavBudget, &QPushButton::clicked, this, [=]() {
        updateNavIcons(1);
        ui->lblPageBadge->setText("BUDGET");
        ui->lblBottomQuote->setText("Do you have a thick wallet ?");
        ui->lblBottomStatus->setText("Am I Rich?");
        budgetLeftStack->setCurrentIndex(0);
        budgetRightStack->setCurrentIndex(0);
        budgetUi->btnBudgetEdit->setVisible(true);
        mainStack->slideToIndex(1);
        budgetDonut->replayAnimation();
    });

    connect(ui->btnNavExpenses, &QPushButton::clicked, this, [=]() {
        updateNavIcons(2);
        ui->lblPageBadge->setText("EXPENSES");
        ui->lblBottomQuote->setText("I'am a crazy rich !");
        ui->lblBottomStatus->setText("A Big Spender");
        refreshExpensesList(expensesUi->calendarExpenses->selectedDate());
        mainStack->slideToIndex(2);
        dailyExpenseBar->replayAnimation();
    });
}

void MainWindow::setupHomeSubPages()
{
    homeRightStack = new AnimatedStackedWidget(homeUi->homeRightCard);
    homeUi->homeRightCardLayout->addWidget(homeRightStack);

    // === [0] Period Expense List ===
    auto *pagePeriodList = new QWidget();
    auto *periodListLayout = new QVBoxLayout(pagePeriodList);
    periodListLayout->setContentsMargins(26, 22, 26, 22);
    periodListLayout->setSpacing(16);

    auto *headerRow = new QHBoxLayout();
    headerRow->setSpacing(12);

    auto *titleCol = new QVBoxLayout();
    titleCol->setSpacing(2);

    lblHomePeriodRange = new QLabel(pagePeriodList);
    lblHomePeriodRange->setStyleSheet("font-family: 'Plus Jakarta Sans'; font-size: 12px; font-weight: 700; color: #21334E;");

    lblHomePeriodTotal = new QLabel("Total Expenses : Rp.0,00", pagePeriodList);
    lblHomePeriodTotal->setStyleSheet("font-family: 'Space Grotesk'; font-size: 17px; font-weight: 800; color: #21334E;");

    titleCol->addWidget(lblHomePeriodRange);
    titleCol->addWidget(lblHomePeriodTotal);

    btnSelectPeriod = new QPushButton("SELECT PERIOD", pagePeriodList);
    btnSelectPeriod->setIcon(createVectorIcon("calendar", Qt::white, 16));
    btnSelectPeriod->setIconSize(QSize(16, 16));
    btnSelectPeriod->setCursor(Qt::PointingHandCursor);
    btnSelectPeriod->setProperty("class", "periodPillBtn");
    applySoftShadow(btnSelectPeriod, 14, 3);

    headerRow->addLayout(titleCol, 1);
    headerRow->addWidget(btnSelectPeriod, 0, Qt::AlignVCenter);

    auto *scrollArea = new QScrollArea(pagePeriodList);
    scrollArea->setWidgetResizable(true);
    scrollArea->setStyleSheet("QScrollArea, QWidget#homePeriodScrollContent { background: transparent; border: none; }");

    auto *scrollContent = new QWidget(scrollArea);
    scrollContent->setObjectName("homePeriodScrollContent");
    homeExpensesItemsLayout = new QVBoxLayout(scrollContent);
    homeExpensesItemsLayout->setContentsMargins(2, 2, 6, 4);
    homeExpensesItemsLayout->setSpacing(12);
    scrollArea->setWidget(scrollContent);

    periodListLayout->addLayout(headerRow);
    periodListLayout->addWidget(scrollArea, 1);

    // === [1] Select Period Calendar ===
    auto *pagePeriodCalendar = new QWidget();
    auto *calPageLayout = new QVBoxLayout(pagePeriodCalendar);
    calPageLayout->setContentsMargins(32, 24, 32, 24);
    calPageLayout->setSpacing(18);

    auto *lblSelectTitle = new QLabel("SELECT PERIOD", pagePeriodCalendar);
    lblSelectTitle->setAlignment(Qt::AlignCenter);
    lblSelectTitle->setProperty("class", "cardHeader");

    homePeriodCalendar = new QCalendarWidget(pagePeriodCalendar);
    homePeriodCalendar->setGridVisible(false);
    homePeriodCalendar->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
    homePeriodCalendar->setStyleSheet(
        "QCalendarWidget {"
        "  background-color: #F1F3F6;"
        "  border: 1.5px solid #21334E;"
        "  border-radius: 18px;"
        "}"
        "QCalendarWidget QWidget#qt_calendar_navigationbar {"
        "  background-color: #F1F3F6;"
        "  border-top-left-radius: 18px;"
        "  border-top-right-radius: 18px;"
        "  padding: 4px;"
        "}"
        "QCalendarWidget QToolButton {"
        "  color: #21334E;"
        "  font-weight: bold;"
        "  font-size: 13px;"
        "  background: transparent;"
        "  border: none;"
        "}"
        "QCalendarWidget QAbstractItemView:enabled {"
        "  background-color: #F1F3F6;"
        "  color: #21334E;"
        "  selection-background-color: #50729D;"
        "  selection-color: #FFFFFF;"
        "  outline: none;"
        "  font-size: 12px;"
        "}"
        "QCalendarWidget QAbstractItemView:disabled {"
        "  color: #A5B8D4;"
        "}"
    );

    auto *btnConfirmPeriod = new QPushButton("CONFIRM", pagePeriodCalendar);
    btnConfirmPeriod->setMinimumSize(180, 44);
    btnConfirmPeriod->setCursor(Qt::PointingHandCursor);
    btnConfirmPeriod->setProperty("class", "primaryPillBtn");
    applySoftShadow(btnConfirmPeriod, 16, 4);

    calPageLayout->addWidget(lblSelectTitle);
    calPageLayout->addWidget(homePeriodCalendar, 1);
    calPageLayout->addWidget(btnConfirmPeriod, 0, Qt::AlignHCenter);

    homeRightStack->addWidget(pagePeriodList);     // 0
    homeRightStack->addWidget(pagePeriodCalendar); // 1

    connect(btnSelectPeriod, &QPushButton::clicked, this, [this]() {
        m_tempRangeStart = m_periodStart;
        m_tempRangeEnd = m_periodEnd;
        m_rangeClickStep = 0;
        homePeriodCalendar->setSelectedDate(m_periodStart);
        updateHomePeriodCalendarHighlights();
        homeRightStack->slideToIndex(1);
    });

    connect(homePeriodCalendar, &QCalendarWidget::clicked, this, [this](const QDate &date) {
        if (m_rangeClickStep == 0) {
            m_tempRangeStart = date;
            m_tempRangeEnd = date;
            m_rangeClickStep = 1;
        } else {
            if (date < m_tempRangeStart) {
                m_tempRangeEnd = m_tempRangeStart;
                m_tempRangeStart = date;
            } else {
                m_tempRangeEnd = date;
            }
            m_rangeClickStep = 0;
        }
        updateHomePeriodCalendarHighlights();
    });

    connect(homePeriodCalendar, &QCalendarWidget::currentPageChanged, this, [this](int, int) {
        updateHomePeriodCalendarHighlights();
    });

    connect(btnConfirmPeriod, &QPushButton::clicked, this, [this]() {
        m_periodStart = m_tempRangeStart;
        m_periodEnd = m_tempRangeEnd;
        refreshHomePeriodList();
        homeRightStack->slideToIndex(0);
    });
}

void MainWindow::setupBudgetSubPages()
{
    // === LEFT CARD STACK: [0] Total Budget Donut + Exact Values <-> [1] Edit Total Monthly Budget ===
    budgetLeftStack = new AnimatedStackedWidget(budgetUi->budgetLeftCard);
    budgetUi->budgetLeftCardLayout->addWidget(budgetLeftStack);

    auto *pageTotalView = new QWidget();
    auto *totalViewLayout = new QVBoxLayout(pageTotalView);
    totalViewLayout->setContentsMargins(24, 20, 24, 20);
    totalViewLayout->setSpacing(10);

    auto *lblTotalHdr = new QLabel("TOTAL BUDGET", pageTotalView);
    lblTotalHdr->setAlignment(Qt::AlignCenter);
    lblTotalHdr->setProperty("class", "cardHeader");

    budgetDonut = new DonutChartWidget(pageTotalView);

    auto *metricsGrid = new QGridLayout();
    metricsGrid->setHorizontalSpacing(8);
    metricsGrid->setVerticalSpacing(6);

    auto *lblM1 = new QLabel("Total Budget", pageTotalView);     lblM1->setProperty("class", "metricRowLabel");
    auto *col1  = new QLabel(":", pageTotalView);                col1->setProperty("class", "metricRowLabel");
    lblBudgetTotalExact = new QLabel("Rp.0,00", pageTotalView);  lblBudgetTotalExact->setProperty("class", "metricRowValue");

    auto *lblM2 = new QLabel("Total Expenses", pageTotalView);   lblM2->setProperty("class", "metricRowLabel");
    auto *col2  = new QLabel(":", pageTotalView);                col2->setProperty("class", "metricRowLabel");
    lblBudgetSpentExact = new QLabel("Rp.0,00", pageTotalView);  lblBudgetSpentExact->setProperty("class", "metricRowValue");

    auto *lblM3 = new QLabel("Remaining Budget", pageTotalView); lblM3->setProperty("class", "metricRowLabel");
    auto *col3  = new QLabel(":", pageTotalView);                col3->setProperty("class", "metricRowLabel");
    lblBudgetRemainingExact = new QLabel("Rp.0,00", pageTotalView); lblBudgetRemainingExact->setProperty("class", "metricRowValue");

    metricsGrid->addWidget(lblM1, 0, 0); metricsGrid->addWidget(col1, 0, 1); metricsGrid->addWidget(lblBudgetTotalExact, 0, 2);
    metricsGrid->addWidget(lblM2, 1, 0); metricsGrid->addWidget(col2, 1, 1); metricsGrid->addWidget(lblBudgetSpentExact, 1, 2);
    metricsGrid->addWidget(lblM3, 2, 0); metricsGrid->addWidget(col3, 2, 1); metricsGrid->addWidget(lblBudgetRemainingExact, 2, 2);
    metricsGrid->setColumnStretch(2, 1);

    totalViewLayout->addWidget(lblTotalHdr);
    totalViewLayout->addWidget(budgetDonut, 1);
    totalViewLayout->addLayout(metricsGrid);

    auto *pageEditTotal = new QWidget();
    auto *editTotalLayout = new QVBoxLayout(pageEditTotal);
    editTotalLayout->setContentsMargins(24, 24, 24, 24);
    editTotalLayout->setSpacing(18);

    auto *lblEditTitle = new QLabel("TOTAL MONTHLY BUDGET", pageEditTotal);
    lblEditTitle->setAlignment(Qt::AlignCenter);
    lblEditTitle->setWordWrap(true);
    lblEditTitle->setProperty("class", "subCardHeader");

    auto *editFormRow = new QHBoxLayout();
    editFormRow->setSpacing(10);
    auto *lblAmt = new QLabel("Total Budget :", pageEditTotal);
    lblAmt->setProperty("class", "formLabel");
    inputEditTotalBudget = new QLineEdit(pageEditTotal);
    inputEditTotalBudget->setPlaceholderText("Rp.....");
    editFormRow->addWidget(lblAmt);
    editFormRow->addWidget(inputEditTotalBudget, 1);

    auto *editFooter = new QHBoxLayout();
    auto *btnEditBack = new QPushButton("↩ BACK", pageEditTotal);
    btnEditBack->setCursor(Qt::PointingHandCursor);
    btnEditBack->setProperty("class", "backBtn");

    auto *btnEditSave = new QPushButton("SAVE", pageEditTotal);
    btnEditSave->setCursor(Qt::PointingHandCursor);
    btnEditSave->setProperty("class", "primaryPillBtn");
    applySoftShadow(btnEditSave, 16, 4);

    editFooter->addWidget(btnEditBack);
    editFooter->addStretch();
    editFooter->addWidget(btnEditSave);

    editTotalLayout->addWidget(lblEditTitle);
    editTotalLayout->addLayout(editFormRow);
    editTotalLayout->addStretch();
    editTotalLayout->addLayout(editFooter);

    budgetLeftStack->addWidget(pageTotalView); // 0
    budgetLeftStack->addWidget(pageEditTotal); // 1

    connect(budgetUi->btnBudgetEdit, &QPushButton::clicked, this, [this]() {
        auto budget = m_budgets.budgetFor(currentMonthKey());
        inputEditTotalBudget->setText(QString::number(budget ? budget->total : 0));
        budgetUi->btnBudgetEdit->setVisible(false);
        budgetLeftStack->slideToIndex(1);
    });
    connect(btnEditBack, &QPushButton::clicked, this, [this]() {
        budgetUi->btnBudgetEdit->setVisible(true);
        budgetLeftStack->slideToIndex(0);
    });
    connect(btnEditSave, &QPushButton::clicked, this, [this]() {
        qint64 newVal = parseAmount(inputEditTotalBudget->text());
        auto status = m_budgets.setMonthlyBudget(currentMonthKey(), newVal);
        if (!status.ok()) {
            QMessageBox::warning(this, "Invalid Input", status.error);
            return;
        }
        refreshAllUI(true);
        budgetUi->btnBudgetEdit->setVisible(true);
        budgetLeftStack->slideToIndex(0);
    });

    // === RIGHT CARD STACK: [0] Scrollable Category List <-> [1] Add Category ===
    budgetRightStack = new AnimatedStackedWidget(budgetUi->budgetRightCard);
    budgetUi->budgetRightCardLayout->addWidget(budgetRightStack);

    auto *pageCatList = new QWidget();
    auto *catPageLayout = new QVBoxLayout(pageCatList);
    catPageLayout->setContentsMargins(26, 22, 26, 22);
    catPageLayout->setSpacing(14);

    auto *lblCatHdr = new QLabel("BUDGET CATEGORY", pageCatList);
    lblCatHdr->setAlignment(Qt::AlignCenter);
    lblCatHdr->setProperty("class", "cardHeader");

    auto *catScrollArea = new QScrollArea(pageCatList);
    catScrollArea->setWidgetResizable(true);
    catScrollArea->setStyleSheet("QScrollArea, QWidget#budgetCatScrollContent { background: transparent; border: none; }");

    auto *catScrollContent = new QWidget(catScrollArea);
    catScrollContent->setObjectName("budgetCatScrollContent");
    budgetCatItemsLayout = new QVBoxLayout(catScrollContent);
    budgetCatItemsLayout->setContentsMargins(2, 2, 6, 4);
    budgetCatItemsLayout->setSpacing(12);
    catScrollArea->setWidget(catScrollContent);

    auto *btnAddCategory = new QPushButton("ADD CATEGORY  +", pageCatList);
    btnAddCategory->setMinimumSize(210, 42);
    btnAddCategory->setCursor(Qt::PointingHandCursor);
    btnAddCategory->setProperty("class", "primaryPillBtn");
    applySoftShadow(btnAddCategory, 16, 4);

    catPageLayout->addWidget(lblCatHdr);
    catPageLayout->addWidget(catScrollArea, 1);
    catPageLayout->addWidget(btnAddCategory, 0, Qt::AlignHCenter);

    auto *pageNewCat = new QWidget();
    auto *newCatLayout = new QVBoxLayout(pageNewCat);
    newCatLayout->setContentsMargins(32, 24, 32, 24);
    newCatLayout->setSpacing(18);

    auto *lblNewCatHdr = new QLabel("ADD CATEGORY", pageNewCat);
    lblNewCatHdr->setAlignment(Qt::AlignCenter);
    lblNewCatHdr->setProperty("class", "cardHeader");

    auto *catGrid = new QGridLayout();
    catGrid->setHorizontalSpacing(12);
    catGrid->setVerticalSpacing(16);

    auto *l1 = new QLabel("Category Name", pageNewCat); l1->setProperty("class", "formLabel");
    auto *c1 = new QLabel(":", pageNewCat);             c1->setProperty("class", "formLabel");
    inputNewCatName = new QLineEdit(pageNewCat);
    inputNewCatName->setPlaceholderText("text/name/etc");

    auto *l2 = new QLabel("Budget Amount", pageNewCat); l2->setProperty("class", "formLabel");
    auto *c2 = new QLabel(":", pageNewCat);             c2->setProperty("class", "formLabel");
    inputNewCatAmount = new QLineEdit(pageNewCat);
    inputNewCatAmount->setPlaceholderText("Rp.25.000..........");

    auto *l3 = new QLabel("Icon", pageNewCat);          l3->setProperty("class", "formLabel");
    auto *c3 = new QLabel(":", pageNewCat);             c3->setProperty("class", "formLabel");
    comboNewCatIcon = new QComboBox(pageNewCat);
    comboNewCatIcon->setIconSize(QSize(20, 20));
    comboNewCatIcon->setMaximumWidth(175);
    // 7 placeholder icon items (easy to swap with custom asset files later)
    comboNewCatIcon->addItem(createVectorIcon("shopping", QColor("#21334E"), 20), "Icon 1", "shopping");
    comboNewCatIcon->addItem(createVectorIcon("food", QColor("#21334E"), 20), "Icon 2", "food");
    comboNewCatIcon->addItem(createVectorIcon("vehicle", QColor("#21334E"), 20), "Icon 3", "vehicle");
    comboNewCatIcon->addItem(createVectorIcon("study", QColor("#21334E"), 20), "Icon 4", "study");
    comboNewCatIcon->addItem(createVectorIcon("other", QColor("#21334E"), 20), "Icon 5", "other");
    comboNewCatIcon->addItem(createVectorIcon("placeholder_6", QColor("#21334E"), 20), "Icon 6", "placeholder_6");
    comboNewCatIcon->addItem(createVectorIcon("placeholder_7", QColor("#21334E"), 20), "Icon 7", "placeholder_7");

    catGrid->addWidget(l1, 0, 0); catGrid->addWidget(c1, 0, 1); catGrid->addWidget(inputNewCatName, 0, 2);
    catGrid->addWidget(l2, 1, 0); catGrid->addWidget(c2, 1, 1); catGrid->addWidget(inputNewCatAmount, 1, 2);
    catGrid->addWidget(l3, 2, 0); catGrid->addWidget(c3, 2, 1); catGrid->addWidget(comboNewCatIcon, 2, 2, Qt::AlignLeft);

    auto *newCatFooter = new QHBoxLayout();
    auto *btnCatBack = new QPushButton("↩ BACK", pageNewCat);
    btnCatBack->setCursor(Qt::PointingHandCursor);
    btnCatBack->setProperty("class", "backBtn");

    auto *btnCatSave = new QPushButton("SAVE", pageNewCat);
    btnCatSave->setCursor(Qt::PointingHandCursor);
    btnCatSave->setProperty("class", "primaryPillBtn");
    applySoftShadow(btnCatSave, 16, 4);

    newCatFooter->addWidget(btnCatBack);
    newCatFooter->addStretch();
    newCatFooter->addWidget(btnCatSave);

    newCatLayout->addWidget(lblNewCatHdr);
    newCatLayout->addLayout(catGrid);
    newCatLayout->addStretch();
    newCatLayout->addLayout(newCatFooter);

    budgetRightStack->addWidget(pageCatList); // 0
    budgetRightStack->addWidget(pageNewCat);  // 1

    connect(btnAddCategory, &QPushButton::clicked, this, [this]() {
        budgetRightStack->slideToIndex(1);
    });

    connect(btnCatBack, &QPushButton::clicked, this, [this]() {
        budgetRightStack->slideToIndex(0);
    });

    connect(btnCatSave, &QPushButton::clicked, this, [this]() {
        QString name = inputNewCatName->text().trimmed();
        qint64 amt = parseAmount(inputNewCatAmount->text());
        QString iconKey = comboNewCatIcon->currentData().toString();

        auto result = m_budgets.addCategory(currentMonthKey(), name, amt, iconKey);
        if (!result.ok()) {
            QMessageBox::warning(this, "Invalid Input", result.error);
            return;
        }

        inputNewCatName->clear();
        inputNewCatAmount->clear();

        refreshAllUI(true);
        budgetRightStack->slideToIndex(0);
    });
}

// ============================================================================
// Refresh & Render UI
// ============================================================================
void MainWindow::updateHomePeriodCalendarHighlights()
{
    homePeriodCalendar->setDateTextFormat(QDate(), QTextCharFormat());

    QDate start = qMin(m_tempRangeStart, m_tempRangeEnd);
    QDate end = qMax(m_tempRangeStart, m_tempRangeEnd);
    if (!start.isValid() || !end.isValid()) return;

    QTextCharFormat inRangeFormat;
    inRangeFormat.setFontWeight(QFont::Bold);
    inRangeFormat.setForeground(QColor("#21334E"));
    inRangeFormat.setBackground(QColor("#DFE4EC"));

    QTextCharFormat endpointFormat;
    endpointFormat.setFontWeight(QFont::Bold);
    endpointFormat.setForeground(QColor("#FFFFFF"));
    endpointFormat.setBackground(QColor("#50729D"));

    for (QDate d = start; d <= end; d = d.addDays(1)) {
        if (d == start || d == end) {
            homePeriodCalendar->setDateTextFormat(d, endpointFormat);
        } else {
            homePeriodCalendar->setDateTextFormat(d, inRangeFormat);
        }
    }
}

void MainWindow::refreshHomePeriodList()
{
    QLocale enLocale(QLocale::English, QLocale::UnitedStates);
    lblHomePeriodRange->setText(QString("%1 - %2").arg(
        enLocale.toString(m_periodStart, "dd MMMM yyyy"),
        enLocale.toString(m_periodEnd, "dd MMMM yyyy")
    ));

    QLayoutItem *child;
    while ((child = homeExpensesItemsLayout->takeAt(0)) != nullptr) {
        if (child->widget()) child->widget()->deleteLater();
        delete child;
    }

    QList<Expense> periodExpenses;
    QDate cursor(m_periodStart.year(), m_periodStart.month(), 1);
    QDate endMonth(m_periodEnd.year(), m_periodEnd.month(), 1);

    while (cursor <= endMonth) {
        const auto monthItems = m_expenses.historyByMonth(monthKey(cursor));
        for (const auto &e : monthItems) {
            if (e.date >= m_periodStart && e.date <= m_periodEnd) {
                periodExpenses.append(e);
            }
        }
        cursor = cursor.addMonths(1);
    }

    Money totalPeriodSpent = 0;
    for (const auto &e : periodExpenses) {
        totalPeriodSpent += e.amount;
        const auto budget = m_budgets.budgetFor(monthKey(e.date));
        const Category *cat = budget ? budget->findCategory(e.categoryId) : nullptr;
        QString catName = cat ? cat->name : QString("Other");
        QString iconKey = cat ? cat->iconKey : QString("other");
        QString itemName = e.name.isEmpty() ? e.note : e.name;

        homeExpensesItemsLayout->addWidget(
            new ExpenseItemWidget(catName, itemName, formatRupiah(e.amount), iconKey, e.note)
        );
    }

    lblHomePeriodTotal->setText(QString("Total Expenses : %1").arg(formatRupiah(totalPeriodSpent)));

    if (periodExpenses.isEmpty()) {
        auto *emptyLbl = new QLabel("No expenses recorded in this period.", homeUi->homeRightCard);
        emptyLbl->setAlignment(Qt::AlignCenter);
        emptyLbl->setStyleSheet("color: #A5B8D4; font-size: 14px; font-weight: 700; padding: 40px 0;");
        homeExpensesItemsLayout->addWidget(emptyLbl);
    }

    homeExpensesItemsLayout->addStretch();
}

void MainWindow::refreshBudgetCategoriesList()
{
    QLayoutItem *child;
    while ((child = budgetCatItemsLayout->takeAt(0)) != nullptr) {
        if (child->widget()) child->widget()->deleteLater();
        delete child;
    }

    auto summary = m_reports.summary(currentMonthKey());
    if (!summary || summary->categories.isEmpty()) {
        auto *emptyLbl = new QLabel("No categories yet. Click 'ADD CATEGORY +' below.", budgetUi->budgetRightCard);
        emptyLbl->setAlignment(Qt::AlignCenter);
        emptyLbl->setStyleSheet("color: #A5B8D4; font-size: 13px; font-weight: 700; padding: 30px 0;");
        budgetCatItemsLayout->addWidget(emptyLbl);
        budgetCatItemsLayout->addStretch();
        return;
    }

    for (const auto &cs : summary->categories) {
        qint64 remaining = qMax<qint64>(0, cs.remaining());
        int pct = (cs.category.limit > 0) ? qRound((remaining * 100.0) / cs.category.limit) : 0;
        budgetCatItemsLayout->addWidget(
            new CategoryPillWidget(cs.category.name, formatRupiah(remaining), pct, cs.category.iconKey)
        );
    }
    budgetCatItemsLayout->addStretch();
}

void MainWindow::updateCalendarHighlights()
{
    expensesUi->calendarExpenses->setDateTextFormat(QDate(), QTextCharFormat());

    QTextCharFormat hasExpFormat;
    hasExpFormat.setFontWeight(QFont::Bold);
    hasExpFormat.setForeground(QColor("#50729D"));
    hasExpFormat.setBackground(QColor("#DFE4EC"));

    QDate shownMonth(expensesUi->calendarExpenses->yearShown(),
                     expensesUi->calendarExpenses->monthShown(), 1);
    const auto monthExpenses = m_expenses.historyByMonth(monthKey(shownMonth));

    QSet<QDate> markedDates;
    for (const auto &e : monthExpenses) {
        if (e.date.isValid() && !markedDates.contains(e.date)) {
            expensesUi->calendarExpenses->setDateTextFormat(e.date, hasExpFormat);
            markedDates.insert(e.date);
        }
    }

    QDate selectedDate = expensesUi->calendarExpenses->selectedDate();
    if (selectedDate.isValid()) {
        QTextCharFormat selectedFormat;
        selectedFormat.setFontWeight(QFont::Bold);
        selectedFormat.setForeground(QColor("#FFFFFF"));
        selectedFormat.setBackground(QColor("#50729D"));
        expensesUi->calendarExpenses->setDateTextFormat(selectedDate, selectedFormat);
    }
}

void MainWindow::refreshExpensesList(const QDate &filterDate)
{
    QLayoutItem *child;
    while ((child = expensesUi->expensesItemsLayout->takeAt(0)) != nullptr) {
        if (child->widget()) child->widget()->deleteLater();
        delete child;
    }

    QDate activeDate = filterDate.isValid() ? filterDate : QDate::currentDate();
    expensesUi->lblSelectedDateBadge->setText(activeDate.toString("dd MMM yyyy"));

    const auto dayExpenses = m_expenses.historyByDate(activeDate);
    const auto budget = m_budgets.budgetFor(monthKey(activeDate));

    Money dailySpent = 0;
    for (const auto &e : dayExpenses) {
        dailySpent += e.amount;
        const Category *cat = budget ? budget->findCategory(e.categoryId) : nullptr;
        QString catName = cat ? cat->name : QString("Other");
        QString iconKey = cat ? cat->iconKey : QString("other");
        QString itemName = e.name.isEmpty() ? e.note : e.name;

        auto *item = new ExpenseItemWidget(
            catName, itemName, formatRupiah(e.amount), iconKey, e.note
        );
        expensesUi->expensesItemsLayout->addWidget(item);
    }

    // Update Daily Report Card
    Money monthTotal = budget ? budget->total : 0;
    int dailySpentPct = (monthTotal > 0)
        ? qBound(0, qRound((dailySpent * 100.0) / monthTotal), 100)
        : (dailySpent > 0 ? 100 : 0);

    dailyExpenseBar->setPercent(dailySpentPct, true);
    expensesUi->lblDailyExpenseAmount->setText(formatRupiah(dailySpent));

    if (dayExpenses.isEmpty()) {
        auto *emptyLbl = new QLabel("No expenses recorded on this date.", expensesUi->expensesScrollContent);
        emptyLbl->setAlignment(Qt::AlignCenter);
        emptyLbl->setStyleSheet("color: #A5B8D4; font-size: 14px; font-weight: 700; padding: 40px 0;");
        expensesUi->expensesItemsLayout->addWidget(emptyLbl);
    }

    expensesUi->expensesItemsLayout->addStretch();
}

void MainWindow::refreshAllUI(bool animateCharts)
{
    auto summary = m_reports.summary(currentMonthKey());
    Money totalBudget = summary ? summary->budget.total : 0;
    Money totalSpent = summary ? summary->totalSpent : 0;
    Money remaining = summary ? qMax<Money>(0, summary->remaining()) : 0;

    int remainingPct = (totalBudget > 0) ? qBound(0, qRound((remaining * 100.0) / totalBudget), 100) : 0;
    int spentPct = (totalBudget > 0)
        ? qBound(0, qRound((totalSpent * 100.0) / totalBudget), 100)
        : (totalSpent > 0 ? 100 : 0);

    // 1. Homepage Left Top (Monthly Report)
    homeMonthlyBar->setPercent(spentPct, animateCharts);
    homeUi->lblHomeMonthlySpent->setText(formatRupiah(totalSpent));

    // 2. Homepage Left Bottom (Scrollable Expenses by Category)
    QLayoutItem *child;
    while ((child = homeUi->homeCategoryListLayout->takeAt(0)) != nullptr) {
        if (child->widget()) child->widget()->deleteLater();
        delete child;
    }

    if (summary && !summary->categories.isEmpty()) {
        for (const auto &cs : summary->categories) {
            int cSpentPct = (cs.category.limit > 0)
                ? qBound(0, qRound((cs.spent * 100.0) / cs.category.limit), 100)
                : 0;
            homeUi->homeCategoryListLayout->addWidget(
                new CategoryPillWidget(cs.category.name, formatRupiah(cs.spent), cSpentPct, cs.category.iconKey)
            );
        }
    } else {
        auto *emptyCatLbl = new QLabel("No categories for this month yet.", homeUi->homeCategoryScrollContent);
        emptyCatLbl->setAlignment(Qt::AlignCenter);
        emptyCatLbl->setStyleSheet("color: #A5B8D4; font-size: 12px; font-weight: 700; padding: 24px 0;");
        homeUi->homeCategoryListLayout->addWidget(emptyCatLbl);
    }
    homeUi->homeCategoryListLayout->addStretch();

    // 3. Homepage Right Card (Period Expenses)
    refreshHomePeriodList();

    // 4. Budget Page (Donut + Exact Values + Scrollable Categories)
    budgetDonut->setPercent(remainingPct, animateCharts);
    lblBudgetTotalExact->setText(formatRupiah(totalBudget));
    lblBudgetSpentExact->setText(formatRupiah(totalSpent));
    lblBudgetRemainingExact->setText(formatRupiah(remaining));
    refreshBudgetCategoriesList();

    // 5. Expenses Page (Calendar + Daily Report + Scrollable List)
    updateCalendarHighlights();
    refreshExpensesList(expensesUi->calendarExpenses->selectedDate());
}

// ============================================================================
// Helpers
// ============================================================================
QString MainWindow::currentMonthKey() const
{
    return monthKey(QDate::currentDate());
}

QString MainWindow::formatRupiah(qint64 value) const
{
    QLocale idLocale(QLocale::Indonesian, QLocale::Indonesia);
    return QString("Rp.%1,00").arg(idLocale.toString(value));
}

qint64 MainWindow::parseAmount(const QString &raw) const
{
    QString cleaned = raw.section(',', 0, 0);
    cleaned.remove(QRegularExpression("[^0-9]"));
    return cleaned.toLongLong();
}