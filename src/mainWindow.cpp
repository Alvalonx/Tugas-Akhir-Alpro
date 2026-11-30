#include "mainWindow.h"

#include "ui_mainWindow.h"
#include "ui_homePage.h"
#include "ui_budgetPage.h"
#include "ui_expensePage.h"
#include "ui_newExpensePage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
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
    mainStack->addWidget(newExpensesWidget); // 3: New Expenses
    ui->mainStackLayout->addWidget(mainStack);

    // Pasang Donut Chart Homepage
    homeDonut = new DonutChartWidget(homeWidget);
    homeUi->homeDonutLayout->addWidget(homeDonut);

    // Efek Soft Shadow
    applySoftShadow(ui->sidebarFrame, 24, 4);
    applySoftShadow(ui->lblPageBadge, 14, 2);
    applySoftShadow(ui->lblBottomQuote, 14, 2);
    applySoftShadow(homeUi->homeLeftCard, 26, 6);
    applySoftShadow(homeUi->homeRightCard, 26, 6);
    applySoftShadow(homeUi->btnViewExpenses, 16, 4);
    applySoftShadow(budgetUi->budgetLeftCard, 26, 6);
    applySoftShadow(budgetUi->budgetRightCard, 26, 6);
    applySoftShadow(expensesUi->datesCard, 26, 6);
    applySoftShadow(expensesUi->expensesListCard, 26, 6);
    applySoftShadow(expensesUi->btnNewExpense, 16, 4);
    applySoftShadow(newExpensesUi->newExpenseCard, 26, 6);
    applySoftShadow(newExpensesUi->btnNewExpSave, 16, 4);

    setupNavigation();
    setupBudgetSubPages();

    // Events Halaman Expenses & New Expenses
    QDate today = QDate::currentDate();
    expensesUi->calendarExpenses->setSelectedDate(today);
    newExpensesUi->inputExpDate->setDate(today);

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

    connect(newExpensesUi->inputExpDate, &QDateEdit::dateChanged, this, [this](const QDate &date) {
        populateExpenseCategoriesForDate(date);
    });

    connect(expensesUi->btnNewExpense, &QPushButton::clicked, this, [this]() {
        QDate selectedDate = expensesUi->calendarExpenses->selectedDate();
        newExpensesUi->inputExpDate->setDate(selectedDate);
        populateExpenseCategoriesForDate(selectedDate);
        ui->lblPageBadge->setText("NEW EXPENSES");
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
        QDate dt = newExpensesUi->inputExpDate->date();
        QString desc = newExpensesUi->inputExpDesc->toPlainText().trimmed();

        auto result = m_expenses.addExpense(categoryId, name, amt, dt, desc);
        if (!result.ok()) {
            QMessageBox::warning(this, "Cannot Add Expense", result.error);
            return;
        }

        newExpensesUi->inputExpName->clear();
        newExpensesUi->inputExpAmount->clear();
        newExpensesUi->inputExpDesc->clear();

        // Fokus kalender ke tanggal transaksi yang baru ditambahkan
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
        newExpensesUi->comboExpCategory->addItem(c.name, c.id);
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
        mainStack->slideToIndex(0);
        homeDonut->replayAnimation();
    });

    connect(ui->btnNavBudget, &QPushButton::clicked, this, [=]() {
        updateNavIcons(1);
        ui->lblPageBadge->setText("BUDGET");
        ui->lblBottomQuote->setText("Do you have a thick wallet ?");
        ui->lblBottomStatus->setText("Am I Rich?");
        budgetLeftStack->setCurrentIndex(0);
        budgetRightStack->setCurrentIndex(0);
        rebuildPaginationButtons();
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
    });

    connect(homeUi->btnViewExpenses, &QPushButton::clicked, this, [=]() {
        ui->btnNavExpenses->setChecked(true);
        emit ui->btnNavExpenses->clicked();
    });
}

void MainWindow::setupBudgetSubPages()
{
    // === LEFT CARD STACK: [0] Total Budget Donut <-> [1] Edit Total Budget ===
    budgetLeftStack = new AnimatedStackedWidget(budgetUi->budgetLeftCard);
    budgetUi->budgetLeftCardLayout->addWidget(budgetLeftStack);

    auto *pageTotalView = new QWidget();
    auto *totalViewLayout = new QVBoxLayout(pageTotalView);
    totalViewLayout->setContentsMargins(24, 22, 24, 24);
    totalViewLayout->setSpacing(12);

    auto *lblTotalHdr = new QLabel("TOTAL BUDGET", pageTotalView);
    lblTotalHdr->setAlignment(Qt::AlignCenter);
    lblTotalHdr->setProperty("class", "subCardHeader");

    budgetDonut = new DonutChartWidget(pageTotalView);

    auto *lblBudgetAmt = new QLabel("Rp.0,00", pageTotalView);
    lblBudgetAmt->setObjectName("lblBudgetTotalAmt");
    lblBudgetAmt->setAlignment(Qt::AlignCenter);
    lblBudgetAmt->setProperty("class", "currencyLabel");

    auto *btnEdit = new QPushButton("EDIT", pageTotalView);
    btnEdit->setCursor(Qt::PointingHandCursor);
    btnEdit->setProperty("class", "primaryPillBtn");
    applySoftShadow(btnEdit, 16, 4);

    totalViewLayout->addWidget(lblTotalHdr);
    totalViewLayout->addWidget(budgetDonut, 1);
    totalViewLayout->addWidget(lblBudgetAmt);
    totalViewLayout->addWidget(btnEdit);

    auto *pageEditTotal = new QWidget();
    auto *editTotalLayout = new QVBoxLayout(pageEditTotal);
    editTotalLayout->setContentsMargins(24, 26, 24, 24);
    editTotalLayout->setSpacing(20);

    auto *lblEditTitle = new QLabel("TOTAL BUDGET", pageEditTotal);
    lblEditTitle->setAlignment(Qt::AlignCenter);
    lblEditTitle->setProperty("class", "cardHeader");

    auto *editFormRow = new QHBoxLayout();
    auto *lblAmt = new QLabel("Amount :", pageEditTotal);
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

    connect(btnEdit, &QPushButton::clicked, this, [this]() {
        auto budget = m_budgets.budgetFor(currentMonthKey());
        inputEditTotalBudget->setText(QString::number(budget ? budget->total : 0));
        budgetLeftStack->slideToIndex(1);
    });
    connect(btnEditBack, &QPushButton::clicked, this, [this]() {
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
        budgetLeftStack->slideToIndex(0);
    });

    // === RIGHT CARD STACK: [0] Category List <-> [1] New Category ===
    budgetRightStack = new AnimatedStackedWidget(budgetUi->budgetRightCard);
    budgetUi->budgetRightCardLayout->addWidget(budgetRightStack);

    auto *pageCatList = new QWidget();
    auto *catPageLayout = new QVBoxLayout(pageCatList);
    catPageLayout->setContentsMargins(26, 22, 26, 22);
    catPageLayout->setSpacing(14);

    auto *lblCatHdr = new QLabel("BUDGET CATEGORY", pageCatList);
    lblCatHdr->setAlignment(Qt::AlignCenter);
    lblCatHdr->setProperty("class", "cardHeader");

    auto *catItemsContainer = new QWidget(pageCatList);
    catItemsContainer->setObjectName("budgetCatItemsContainer");
    auto *catItemsLayout = new QVBoxLayout(catItemsContainer);
    catItemsLayout->setContentsMargins(0, 0, 0, 0);
    catItemsLayout->setSpacing(12);

    catPageLayout->addWidget(lblCatHdr);
    catPageLayout->addWidget(catItemsContainer, 1);

    auto *pageNewCat = new QWidget();
    auto *newCatLayout = new QVBoxLayout(pageNewCat);
    newCatLayout->setContentsMargins(28, 22, 28, 22);
    newCatLayout->setSpacing(16);

    auto *lblNewCatHdr = new QLabel("NEW CATEGORY", pageNewCat);
    lblNewCatHdr->setAlignment(Qt::AlignCenter);
    lblNewCatHdr->setProperty("class", "cardHeader");

    auto *catGrid = new QGridLayout();
    catGrid->setHorizontalSpacing(12);
    catGrid->setVerticalSpacing(14);

    auto *l1 = new QLabel("Name", pageNewCat);   l1->setProperty("class", "formLabel");
    auto *c1 = new QLabel(":", pageNewCat);      c1->setProperty("class", "formLabel");
    inputNewCatName = new QLineEdit(pageNewCat);
    inputNewCatName->setPlaceholderText("text/name/etc");

    auto *l2 = new QLabel("Amount", pageNewCat); l2->setProperty("class", "formLabel");
    auto *c2 = new QLabel(":", pageNewCat);      c2->setProperty("class", "formLabel");
    inputNewCatAmount = new QLineEdit(pageNewCat);
    inputNewCatAmount->setPlaceholderText("Rp.25.000..........");

    auto *l3 = new QLabel("Icon", pageNewCat);   l3->setProperty("class", "formLabel");
    auto *c3 = new QLabel(":", pageNewCat);      c3->setProperty("class", "formLabel");
    comboNewCatIcon = new QComboBox(pageNewCat);
    comboNewCatIcon->setMaximumWidth(140);
    comboNewCatIcon->addItem(createVectorIcon("shopping", QColor("#21334E"), 20), "Shopping", "shopping");
    comboNewCatIcon->addItem(createVectorIcon("food", QColor("#21334E"), 20), "Food", "food");
    comboNewCatIcon->addItem(createVectorIcon("vehicle", QColor("#21334E"), 20), "Vehicle", "vehicle");
    comboNewCatIcon->addItem(createVectorIcon("study", QColor("#21334E"), 20), "Study", "study");
    comboNewCatIcon->addItem(createVectorIcon("other", QColor("#21334E"), 20), "Other", "other");

    catGrid->addWidget(l1, 0, 0); catGrid->addWidget(c1, 0, 1); catGrid->addWidget(inputNewCatName, 0, 2);
    catGrid->addWidget(l2, 1, 0); catGrid->addWidget(c2, 1, 1); catGrid->addWidget(inputNewCatAmount, 1, 2);
    catGrid->addWidget(l3, 2, 0); catGrid->addWidget(c3, 2, 1); catGrid->addWidget(comboNewCatIcon, 2, 2);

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

    connect(btnCatBack, &QPushButton::clicked, this, [this]() {
        budgetRightStack->slideToIndex(0);
        rebuildPaginationButtons();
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

        auto summary = m_reports.summary(currentMonthKey());
        int catCount = summary ? summary->categories.size() : 0;
        currentCategoryPage = qMax(0, (catCount - 1) / 4);
        refreshAllUI(true);
        budgetRightStack->slideToIndex(0);
    });
}

// ============================================================================
// Refresh & Render UI
// ============================================================================
void MainWindow::rebuildPaginationButtons()
{
    QLayoutItem *child;
    while ((child = budgetUi->paginationLayout->takeAt(0)) != nullptr) {
        if (child->widget()) child->widget()->deleteLater();
        delete child;
    }

    auto summary = m_reports.summary(currentMonthKey());
    int catCount = summary ? summary->categories.size() : 0;
    int totalPages = qMax(1, qCeil(catCount / 4.0));
    bool isNewCatOpen = (budgetRightStack->currentIndex() == 1);

    for (int i = 0; i < totalPages; ++i) {
        auto *btn = new QPushButton(QString::number(i + 1), budgetUi->paginationWidget);
        btn->setCursor(Qt::PointingHandCursor);
        btn->setCheckable(true);
        btn->setChecked(!isNewCatOpen && (i == currentCategoryPage));
        btn->setProperty("class", "pageCircleBtn");
        applySoftShadow(btn, 12, 3);

        connect(btn, &QPushButton::clicked, this, [this, i]() {
            currentCategoryPage = i;
            refreshCategoryPage(i);
            if (budgetRightStack->currentIndex() != 0) {
                budgetRightStack->slideToIndex(0);
            }
            rebuildPaginationButtons();
        });
        budgetUi->paginationLayout->addWidget(btn);
    }

    auto *btnPlus = new QPushButton("+", budgetUi->paginationWidget);
    btnPlus->setCursor(Qt::PointingHandCursor);
    btnPlus->setCheckable(true);
    btnPlus->setChecked(isNewCatOpen);
    btnPlus->setProperty("class", "pageCircleBtn");
    applySoftShadow(btnPlus, 12, 3);

    connect(btnPlus, &QPushButton::clicked, this, [this]() {
        budgetRightStack->slideToIndex(1);
        rebuildPaginationButtons();
    });

    budgetUi->paginationLayout->addWidget(btnPlus);
    budgetUi->paginationLayout->addStretch();
}

void MainWindow::refreshCategoryPage(int pageIndex)
{
    auto *container = budgetUi->budgetRightCard->findChild<QWidget *>("budgetCatItemsContainer");
    if (!container) return;

    auto *layout = qobject_cast<QVBoxLayout *>(container->layout());
    QLayoutItem *child;
    while ((child = layout->takeAt(0)) != nullptr) {
        if (child->widget()) child->widget()->deleteLater();
        delete child;
    }

    auto summary = m_reports.summary(currentMonthKey());
    if (!summary || summary->categories.isEmpty()) {
        auto *emptyLbl = new QLabel("No categories yet. Click '+' to add one.", container);
        emptyLbl->setAlignment(Qt::AlignCenter);
        emptyLbl->setStyleSheet("color: #A5B8D4; font-size: 13px; font-weight: 700; padding: 30px 0;");
        layout->addWidget(emptyLbl);
        layout->addStretch();
        return;
    }

    int start = pageIndex * 4;
    int end = qMin(start + 4, summary->categories.size());
    for (int i = start; i < end; ++i) {
        const auto &cs = summary->categories[i];
        qint64 remaining = qMax<qint64>(0, cs.remaining());
        int pct = (cs.category.limit > 0) ? qRound((remaining * 100.0) / cs.category.limit) : 0;
        auto *pill = new CategoryPillWidget(
            cs.category.name, formatRupiah(remaining), pct, cs.category.iconKey, container
        );
        layout->addWidget(pill);
    }
    layout->addStretch();
}

void MainWindow::updateCalendarHighlights()
{
    // Reset format tanggal sebelumnya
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

    // Highlight tanggal yang sedang dipilih agar selalu terlihat jelas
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

    for (const auto &e : dayExpenses) {
        const Category *cat = budget ? budget->findCategory(e.categoryId) : nullptr;
        QString catName = cat ? cat->name : QString("Other");
        QString iconKey = cat ? cat->iconKey : QString("other");
        QString itemName = e.name.isEmpty() ? e.note : e.name;

        auto *item = new ExpenseItemWidget(
            catName, itemName, formatRupiah(e.amount), iconKey, e.note
        );
        expensesUi->expensesItemsLayout->addWidget(item);
    }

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
    Money remaining = summary ? qMax<Money>(0, summary->remaining()) : 0;
    int pct = (totalBudget > 0) ? qRound((remaining * 100.0) / totalBudget) : 0;

    homeUi->lblHomeBudgetAmount->setText(formatRupiah(remaining));
    homeDonut->setPercent(pct, animateCharts);

    if (auto *lblBudgetAmt = budgetUi->budgetLeftCard->findChild<QLabel *>("lblBudgetTotalAmt")) {
        lblBudgetAmt->setText(formatRupiah(remaining));
    }
    budgetDonut->setPercent(pct, animateCharts);

    // Refresh 4 kategori pertama di Homepage
    QLayoutItem *child;
    while ((child = homeUi->homeCategoryListLayout->takeAt(0)) != nullptr) {
        if (child->widget()) child->widget()->deleteLater();
        delete child;
    }

    if (summary) {
        for (int i = 0; i < qMin(4, summary->categories.size()); ++i) {
            const auto &cs = summary->categories[i];
            qint64 rem = qMax<qint64>(0, cs.remaining());
            int cPct = (cs.category.limit > 0) ? qRound((rem * 100.0) / cs.category.limit) : 0;
            homeUi->homeCategoryListLayout->addWidget(
                new CategoryPillWidget(cs.category.name, formatRupiah(rem), cPct, cs.category.iconKey)
            );
        }
    }
    homeUi->homeCategoryListLayout->addStretch();

    refreshCategoryPage(currentCategoryPage);
    rebuildPaginationButtons();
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
    // Abaikan bagian desimal setelah koma (misal ",00"), lalu ambil angkanya saja
    QString cleaned = raw.section(',', 0, 0);
    cleaned.remove(QRegularExpression("[^0-9]"));
    return cleaned.toLongLong();
}