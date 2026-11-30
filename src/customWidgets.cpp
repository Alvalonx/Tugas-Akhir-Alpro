#include "customWidgets.h"

#include <QPainter>
#include <QPainterPath>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QGraphicsOpacityEffect>
#include <QParallelAnimationGroup>
#include <QtMath>

void applySoftShadow(QWidget *widget, int blur, int offsetY)
{
    auto *shadow = new QGraphicsDropShadowEffect(widget);
    shadow->setBlurRadius(blur);
    shadow->setOffset(0, offsetY);
    shadow->setColor(QColor(33, 51, 78, 28));
    widget->setGraphicsEffect(shadow);
}

QIcon createVectorIcon(const QString &iconKey, const QColor &color, int size)
{
    QPixmap pix(size, size);
    pix.fill(Qt::transparent);

    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setPen(QPen(color, 2.2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);

    qreal s = size;
    if (iconKey == "home") {
        QPainterPath path;
        path.moveTo(s * 0.18, s * 0.48);
        path.lineTo(s * 0.50, s * 0.20);
        path.lineTo(s * 0.82, s * 0.48);
        path.lineTo(s * 0.75, s * 0.48);
        path.lineTo(s * 0.75, s * 0.80);
        path.lineTo(s * 0.58, s * 0.80);
        path.lineTo(s * 0.58, s * 0.58);
        path.lineTo(s * 0.42, s * 0.58);
        path.lineTo(s * 0.42, s * 0.80);
        path.lineTo(s * 0.25, s * 0.80);
        path.lineTo(s * 0.25, s * 0.48);
        path.closeSubpath();
        p.setBrush(color);
        p.drawPath(path);
    } else if (iconKey == "wallet") {
        p.setBrush(color);
        p.drawRoundedRect(QRectF(s * 0.18, s * 0.28, s * 0.64, s * 0.48), 5, 5);
        p.setPen(QPen(QColor("#FFFFFF"), 2.0));
        p.drawLine(QPointF(s * 0.22, s * 0.36), QPointF(s * 0.74, s * 0.36));
        p.setBrush(QColor("#FFFFFF"));
        p.drawEllipse(QPointF(s * 0.68, s * 0.54), s * 0.05, s * 0.05);
    } else if (iconKey == "expense") {
        p.setBrush(color);
        p.drawEllipse(QPointF(s * 0.62, s * 0.28), s * 0.13, s * 0.13);
        p.drawRoundedRect(QRectF(s * 0.18, s * 0.48, s * 0.12, s * 0.28), 2, 2);
        QPainterPath hand;
        hand.moveTo(s * 0.34, s * 0.54);
        hand.lineTo(s * 0.56, s * 0.54);
        hand.lineTo(s * 0.78, s * 0.62);
        hand.lineTo(s * 0.74, s * 0.74);
        hand.lineTo(s * 0.34, s * 0.74);
        hand.closeSubpath();
        p.drawPath(hand);
    } else if (iconKey == "calendar") {
        p.setBrush(color);
        p.drawRoundedRect(QRectF(s * 0.18, s * 0.24, s * 0.64, s * 0.58), 4, 4);
        p.drawLine(QPointF(s * 0.34, s * 0.16), QPointF(s * 0.34, s * 0.28));
        p.drawLine(QPointF(s * 0.66, s * 0.16), QPointF(s * 0.66, s * 0.28));
        p.setPen(QPen(QColor("#50729D"), 1.6));
        p.drawLine(QPointF(s * 0.20, s * 0.40), QPointF(s * 0.80, s * 0.40));
    } else if (iconKey == "shopping") {
        p.setBrush(color);
        p.drawRoundedRect(QRectF(s * 0.24, s * 0.36, s * 0.52, s * 0.44), 4, 4);
        p.setBrush(Qt::NoBrush);
        p.drawArc(QRectF(s * 0.36, s * 0.20, s * 0.28, s * 0.30), 0, 180 * 16);
    } else if (iconKey == "food") {
        p.setBrush(color);
        p.drawChord(QRectF(s * 0.20, s * 0.36, s * 0.42, s * 0.26), 0, 180 * 16);
        p.drawRoundedRect(QRectF(s * 0.20, s * 0.64, s * 0.42, s * 0.12), 3, 3);
        p.drawRect(QRectF(s * 0.66, s * 0.34, s * 0.14, s * 0.42));
        p.drawLine(QPointF(s * 0.73, s * 0.22), QPointF(s * 0.78, s * 0.34));
    } else if (iconKey == "vehicle") {
        p.setBrush(color);
        p.drawRoundedRect(QRectF(s * 0.18, s * 0.44, s * 0.64, s * 0.22), 5, 5);
        p.drawRoundedRect(QRectF(s * 0.26, s * 0.32, s * 0.42, s * 0.18), 4, 4);
        p.setBrush(QColor("#F1F3F6"));
        p.drawEllipse(QPointF(s * 0.32, s * 0.68), s * 0.08, s * 0.08);
        p.drawEllipse(QPointF(s * 0.68, s * 0.68), s * 0.08, s * 0.08);
    } else if (iconKey == "study") {
        p.setBrush(color);
        p.drawRoundedRect(QRectF(s * 0.26, s * 0.22, s * 0.48, s * 0.56), 4, 4);
        p.setBrush(QColor("#F1F3F6"));
        p.drawRect(QRectF(s * 0.46, s * 0.22, s * 0.12, s * 0.22));
    } else if (iconKey == "placeholder_6") {
        // Placeholder icon #6 (Star / Reward) - replace with custom asset later
        p.setBrush(color);
        QPainterPath star;
        for (int i = 0; i < 5; ++i) {
            double outerAngle = qDegreesToRadians(-90.0 + i * 72.0);
            double innerAngle = qDegreesToRadians(-90.0 + i * 72.0 + 36.0);
            QPointF outerPt(s * 0.50 + s * 0.30 * qCos(outerAngle),
                            s * 0.50 + s * 0.30 * qSin(outerAngle));
            QPointF innerPt(s * 0.50 + s * 0.13 * qCos(innerAngle),
                            s * 0.50 + s * 0.13 * qSin(innerAngle));
            if (i == 0) star.moveTo(outerPt);
            else star.lineTo(outerPt);
            star.lineTo(innerPt);
        }
        star.closeSubpath();
        p.drawPath(star);
    } else if (iconKey == "placeholder_7") {
        // Placeholder icon #7 (Diamond / Tag) - replace with custom asset later
        p.setBrush(color);
        QPainterPath diamond;
        diamond.moveTo(s * 0.50, s * 0.20);
        diamond.lineTo(s * 0.78, s * 0.50);
        diamond.lineTo(s * 0.50, s * 0.80);
        diamond.lineTo(s * 0.22, s * 0.50);
        diamond.closeSubpath();
        p.drawPath(diamond);
    } else {
        p.setBrush(color);
        p.drawEllipse(QPointF(s * 0.50, s * 0.50), s * 0.26, s * 0.26);
    }

    return QIcon(pix);
}

// ============================================================================
// 1. AnimatedStackedWidget
// ============================================================================
AnimatedStackedWidget::AnimatedStackedWidget(QWidget *parent)
    : QStackedWidget(parent)
{
}

void AnimatedStackedWidget::slideToIndex(int nextIndex)
{
    if (m_isAnimating || nextIndex < 0 || nextIndex >= count() || nextIndex == currentIndex()) {
        if (nextIndex >= 0 && nextIndex < count())
            setCurrentIndex(nextIndex);
        return;
    }

    m_isAnimating = true;
    int prevIndex = currentIndex();
    QWidget *prevWidget = widget(prevIndex);
    QWidget *nextWidget = widget(nextIndex);

    int w = width();
    int h = height();
    int direction = (nextIndex > prevIndex) ? 1 : -1;

    nextWidget->setGeometry(0, 0, w, h);
    nextWidget->move(direction * (w / 5), 0);
    nextWidget->show();
    nextWidget->raise();

    auto *opacityEffect = new QGraphicsOpacityEffect(nextWidget);
    opacityEffect->setOpacity(0.0);
    nextWidget->setGraphicsEffect(opacityEffect);

    auto *posNext = new QPropertyAnimation(nextWidget, "pos");
    posNext->setDuration(240);
    posNext->setStartValue(QPoint(direction * (w / 5), 0));
    posNext->setEndValue(QPoint(0, 0));
    posNext->setEasingCurve(QEasingCurve::OutCubic);

    auto *fadeNext = new QPropertyAnimation(opacityEffect, "opacity");
    fadeNext->setDuration(240);
    fadeNext->setStartValue(0.0);
    fadeNext->setEndValue(1.0);
    fadeNext->setEasingCurve(QEasingCurve::OutCubic);

    auto *group = new QParallelAnimationGroup(this);
    group->addAnimation(posNext);
    group->addAnimation(fadeNext);

    connect(group, &QParallelAnimationGroup::finished, this, [=]() {
        nextWidget->setGraphicsEffect(nullptr);
        setCurrentIndex(nextIndex);
        prevWidget->hide();
        m_isAnimating = false;
        group->deleteLater();
    });

    group->start();
}

// ============================================================================
// 2. DonutChartWidget
// ============================================================================
DonutChartWidget::DonutChartWidget(QWidget *parent)
    : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    m_anim = new QPropertyAnimation(this, "animatedPercent", this);
    m_anim->setDuration(650);
    m_anim->setEasingCurve(QEasingCurve::OutCubic);
}

void DonutChartWidget::setPercent(int percent, bool animate)
{
    m_targetPercent = qBound(0, percent, 100);
    if (!animate) {
        m_animatedPercent = m_targetPercent;
        update();
        return;
    }
    replayAnimation();
}

void DonutChartWidget::replayAnimation()
{
    m_anim->stop();
    m_anim->setStartValue(0.0);
    m_anim->setEndValue(static_cast<double>(m_targetPercent));
    m_anim->start();
}

void DonutChartWidget::setAnimatedPercent(double value)
{
    m_animatedPercent = value;
    update();
}

void DonutChartWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    int side = qMin(width(), height());
    if (side < 40) return;

    qreal thickness = side * 0.20;
    qreal margin = thickness * 0.65;
    QRectF rect((width() - side) / 2.0 + margin,
                (height() - side) / 2.0 + margin,
                side - 2.0 * margin,
                side - 2.0 * margin);

    double pct = qBound(0.0, m_animatedPercent, 100.0);
    double gapDeg = (pct > 3.0 && pct < 97.0) ? 24.0 : 0.0;

    // Arc 1: Slate Blue (#50729D) -> Remaining Budget %
    double primarySpan = (360.0 - 2.0 * gapDeg) * (pct / 100.0);
    double primaryStart = 175.0;

    if (primarySpan > 0.5) {
        QPen penPrimary(QColor("#50729D"), thickness, Qt::SolidLine, Qt::RoundCap);
        p.setPen(penPrimary);
        p.drawArc(rect, qRound(primaryStart * 16), qRound(-primarySpan * 16));
    }

    // Arc 2: Deep Navy (#21334E) -> Used Budget %
    double secondarySpan = (360.0 - 2.0 * gapDeg) - primarySpan;
    double secondaryStart = primaryStart - primarySpan - gapDeg;

    if (secondarySpan > 0.5) {
        QPen penSecondary(QColor("#21334E"), thickness, Qt::SolidLine, Qt::RoundCap);
        p.setPen(penSecondary);
        p.drawArc(rect, qRound(secondaryStart * 16), qRound(-secondarySpan * 16));
    }

    QFont font("Space Grotesk");
    font.setPixelSize(qMax(16, qRound(side * 0.15)));
    font.setBold(true);
    p.setFont(font);
    p.setPen(QColor("#21334E"));
    p.drawText(rect, Qt::AlignCenter, QString("%1%").arg(qRound(pct)));
}

// ============================================================================
// 3. HorizontalProgressBarWidget (Monthly & Daily Report Pill Bar)
// ============================================================================
HorizontalProgressBarWidget::HorizontalProgressBarWidget(QWidget *parent)
    : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    setMinimumHeight(34);
    setMaximumHeight(40);

    m_anim = new QPropertyAnimation(this, "animatedRatio", this);
    m_anim->setDuration(600);
    m_anim->setEasingCurve(QEasingCurve::OutCubic);
    applySoftShadow(this, 14, 3);
}

void HorizontalProgressBarWidget::setPercent(int spentPercent, bool animate)
{
    m_targetPercent = qBound(0, spentPercent, 100);
    if (!animate) {
        m_animatedRatio = m_targetPercent / 100.0;
        update();
        return;
    }
    replayAnimation();
}

void HorizontalProgressBarWidget::replayAnimation()
{
    m_anim->stop();
    m_anim->setStartValue(0.0);
    m_anim->setEndValue(m_targetPercent / 100.0);
    m_anim->start();
}

void HorizontalProgressBarWidget::setAnimatedRatio(double ratio)
{
    m_animatedRatio = ratio;
    update();
}

void HorizontalProgressBarWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    QRectF outerRect(2.0, 2.0, width() - 4.0, height() - 4.0);
    if (outerRect.width() < 80) return;
    qreal radius = outerRect.height() / 2.0;

    // Outer track: Slate Blue (#50729D) -> Remaining %
    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#50729D"));
    p.drawRoundedRect(outerRect, radius, radius);

    // Inner white pill -> Spent %
    qreal minInnerW = 54.0;
    qreal maxInnerW = outerRect.width() - 50.0;
    qreal innerW = minInnerW + (maxInnerW - minInnerW) * qBound(0.0, m_animatedRatio, 1.0);
    innerW = qBound(minInnerW, innerW, qMax(minInnerW, maxInnerW));

    QRectF innerRect(outerRect.x(), outerRect.y(), innerW, outerRect.height());
    p.setPen(QPen(QColor("#DFE4EC"), 1.2));
    p.setBrush(QColor("#FFFFFF"));
    p.drawRoundedRect(innerRect, radius, radius);

    int remPercent = 100 - m_targetPercent;

    QFont pctFont("Space Grotesk");
    pctFont.setPixelSize(12);
    pctFont.setBold(true);
    p.setFont(pctFont);

    // Left percentage (Spent %)
    p.setPen(QColor("#21334E"));
    p.drawText(QRectF(innerRect.x() + 14.0, innerRect.y(), innerRect.width() - 20.0, innerRect.height()),
               Qt::AlignLeft | Qt::AlignVCenter, QString("%1%").arg(m_targetPercent));

    // Right percentage (Remaining %)
    p.setPen(QColor("#FFFFFF"));
    p.drawText(QRectF(outerRect.right() - 48.0, outerRect.y(), 36.0, outerRect.height()),
               Qt::AlignRight | Qt::AlignVCenter, QString("%1%").arg(remPercent));
}

// ============================================================================
// 4. CategoryPillWidget
// ============================================================================
CategoryPillWidget::CategoryPillWidget(const QString &name,
                                       const QString &amountText,
                                       int percent,
                                       const QString &iconKey,
                                       QWidget *parent)
    : QWidget(parent)
    , m_name(name)
    , m_amountText(amountText)
    , m_percent(qBound(0, percent, 100))
    , m_iconKey(iconKey)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    setMinimumHeight(52);
    setMaximumHeight(58);

    m_anim = new QPropertyAnimation(this, "animatedRatio", this);
    m_anim->setDuration(550);
    m_anim->setEasingCurve(QEasingCurve::OutCubic);
    animateIn();
}

void CategoryPillWidget::setAnimatedRatio(double ratio)
{
    m_animatedRatio = ratio;
    update();
}

void CategoryPillWidget::animateIn()
{
    m_anim->stop();
    m_anim->setStartValue(0.0);
    m_anim->setEndValue(m_percent / 100.0);
    m_anim->start();
}

void CategoryPillWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    qreal h = height() - 6.0;
    qreal y = 3.0;
    qreal circleSize = h;

    QRectF circleRect(2.0, y, circleSize, circleSize);
    p.setPen(QPen(QColor("#DFE4EC"), 1.5));
    p.setBrush(QColor("#F1F3F6"));
    p.drawEllipse(circleRect);

    QPixmap iconPix = createVectorIcon(m_iconKey, QColor("#21334E"), qRound(circleSize * 0.52))
                          .pixmap(qRound(circleSize * 0.52), qRound(circleSize * 0.52));
    p.drawPixmap(qRound(circleRect.center().x() - iconPix.width() / 2.0),
                 qRound(circleRect.center().y() - iconPix.height() / 2.0),
                 iconPix);

    qreal pillX = circleSize + 14.0;
    qreal pillW = width() - pillX - 2.0;
    if (pillW < 100) return;

    QRectF outerPill(pillX, y + 2.0, pillW, h - 4.0);
    qreal radius = outerPill.height() / 2.0;

    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#50729D"));
    p.drawRoundedRect(outerPill, radius, radius);

    qreal minInnerW = qMin(pillW * 0.68, 128.0);
    qreal maxInnerW = pillW - 52.0;
    qreal innerW = minInnerW + (maxInnerW - minInnerW) * m_animatedRatio;
    innerW = qBound(minInnerW, innerW, qMax(minInnerW, maxInnerW));

    QRectF innerPill(outerPill.x(), outerPill.y(), innerW, outerPill.height());
    p.setPen(QPen(QColor("#DFE4EC"), 1.2));
    p.setBrush(QColor("#F1F3F6"));
    p.drawRoundedRect(innerPill, radius, radius);

    QFont nameFont("Plus Jakarta Sans");
    nameFont.setPixelSize(13);
    nameFont.setBold(true);
    p.setFont(nameFont);
    p.setPen(QColor("#21334E"));
    p.drawText(QRectF(innerPill.x() + 16, innerPill.y() + 4, innerPill.width() - 22, 18),
               Qt::AlignLeft | Qt::AlignVCenter, m_name);

    QFont amtFont("Space Grotesk");
    amtFont.setPixelSize(10);
    amtFont.setBold(true);
    p.setFont(amtFont);
    p.setPen(QColor("#21334E"));
    p.drawText(QRectF(innerPill.x() + 16, innerPill.y() + 21, innerPill.width() - 22, 16),
               Qt::AlignLeft | Qt::AlignVCenter, m_amountText);

    QFont pctFont("Space Grotesk");
    pctFont.setPixelSize(12);
    pctFont.setBold(true);
    p.setFont(pctFont);
    p.setPen(QColor("#FFFFFF"));
    p.drawText(QRectF(outerPill.right() - 50, outerPill.y(), 38, outerPill.height()),
               Qt::AlignRight | Qt::AlignVCenter, QString("%1%").arg(m_percent));
}

// ============================================================================
// 5. ExpenseItemWidget (No Edit Pencil Icon)
// ============================================================================
ExpenseItemWidget::ExpenseItemWidget(const QString &category,
                                     const QString &itemName,
                                     const QString &amountText,
                                     const QString &iconKey,
                                     const QString &description,
                                     QWidget *parent)
    : QWidget(parent)
{
    auto *outer = new QHBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);

    auto *pill = new QFrame(this);
    pill->setStyleSheet(
        "QFrame { background-color: #F1F3F6; border: 1.5px solid #DFE4EC; border-radius: 26px; }"
    );
    pill->setMinimumHeight(52);
    if (!description.trimmed().isEmpty()) {
        pill->setToolTip(description);
    }
    applySoftShadow(pill, 14, 3);

    auto *row = new QHBoxLayout(pill);
    row->setContentsMargins(16, 6, 22, 6);
    row->setSpacing(12);

    auto *iconLbl = new QLabel(pill);
    iconLbl->setStyleSheet("border: none; background: transparent;");
    iconLbl->setPixmap(createVectorIcon(iconKey, QColor("#21334E"), 26).pixmap(26, 26));

    auto *textCol = new QVBoxLayout();
    textCol->setSpacing(0);
    auto *lblCat = new QLabel(category, pill);
    lblCat->setStyleSheet("border: none; background: transparent; font-family: 'Plus Jakarta Sans'; font-size: 14px; font-weight: 800; color: #21334E;");
    auto *lblItem = new QLabel(itemName, pill);
    lblItem->setStyleSheet("border: none; background: transparent; font-family: 'Plus Jakarta Sans'; font-size: 11px; font-weight: 600; color: #50729D;");
    textCol->addWidget(lblCat);
    textCol->addWidget(lblItem);

    auto *lblAmount = new QLabel(amountText, pill);
    lblAmount->setStyleSheet("border: none; background: transparent; font-family: 'Space Grotesk'; font-size: 13px; font-weight: 700; color: #21334E;");

    row->addWidget(iconLbl);
    row->addLayout(textCol);
    row->addStretch();
    row->addWidget(lblAmount);

    outer->addWidget(pill);
}