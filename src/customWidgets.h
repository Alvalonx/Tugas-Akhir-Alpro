#ifndef CUSTOMWIDGETS_H
#define CUSTOMWIDGETS_H

#include <QWidget>
#include <QStackedWidget>
#include <QPropertyAnimation>
#include <QGraphicsDropShadowEffect>
#include <QIcon>
#include <QString>

void applySoftShadow(QWidget *widget, int blur = 22, int offsetY = 4);
QIcon createVectorIcon(const QString &iconKey, const QColor &color, int size = 28);

class AnimatedStackedWidget : public QStackedWidget
{
    Q_OBJECT
public:
    explicit AnimatedStackedWidget(QWidget *parent = nullptr);
    void slideToIndex(int nextIndex);

private:
    bool m_isAnimating = false;
};

class DonutChartWidget : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(double animatedPercent READ animatedPercent WRITE setAnimatedPercent)

public:
    explicit DonutChartWidget(QWidget *parent = nullptr);
    void setPercent(int percent, bool animate = true);
    void replayAnimation();

    double animatedPercent() const { return m_animatedPercent; }
    void setAnimatedPercent(double value);

    QSize sizeHint() const override { return QSize(210, 210); }
    QSize minimumSizeHint() const override { return QSize(130, 130); }

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    double m_animatedPercent = 0.0;
    int m_targetPercent = 0;
    QPropertyAnimation *m_anim = nullptr;
};

class HorizontalProgressBarWidget : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(double animatedRatio READ animatedRatio WRITE setAnimatedRatio)

public:
    explicit HorizontalProgressBarWidget(QWidget *parent = nullptr);
    void setPercent(int spentPercent, bool animate = true);
    void replayAnimation();

    double animatedRatio() const { return m_animatedRatio; }
    void setAnimatedRatio(double ratio);

    QSize sizeHint() const override { return QSize(280, 38); }
    QSize minimumSizeHint() const override { return QSize(180, 34); }

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    int m_targetPercent = 0;
    double m_animatedRatio = 0.0;
    QPropertyAnimation *m_anim = nullptr;
};

class CategoryPillWidget : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(double animatedRatio READ animatedRatio WRITE setAnimatedRatio)

public:
    explicit CategoryPillWidget(const QString &name,
                                const QString &amountText,
                                int percent,
                                const QString &iconKey,
                                QWidget *parent = nullptr);

    double animatedRatio() const { return m_animatedRatio; }
    void setAnimatedRatio(double ratio);
    void animateIn();

    QSize sizeHint() const override { return QSize(340, 56); }
    QSize minimumSizeHint() const override { return QSize(220, 50); }

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QString m_name;
    QString m_amountText;
    int m_percent = 0;
    QString m_iconKey;
    double m_animatedRatio = 0.0;
    QPropertyAnimation *m_anim = nullptr;
};

class ExpenseItemWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ExpenseItemWidget(const QString &category,
                               const QString &itemName,
                               const QString &amountText,
                               const QString &iconKey,
                               const QString &description = QString(),
                               QWidget *parent = nullptr);
};

#endif // CUSTOMWIDGETS_H