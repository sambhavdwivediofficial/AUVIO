#include "TitleBar.h"

#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>

namespace auvio {

namespace {

enum class Glyph { Folder, Settings };

class IconButton : public QPushButton {
public:
    IconButton(Glyph glyph, QWidget* parent) : QPushButton(parent), m_glyph(glyph) {
        setFixedSize(40, 32);
        setFlat(true);
        setCursor(Qt::PointingHandCursor);
        setAttribute(Qt::WA_Hover, true);
    }

protected:
    void enterEvent(QEnterEvent* event) override {
        update();
        QPushButton::enterEvent(event);
    }

    void leaveEvent(QEvent* event) override {
        update();
        QPushButton::leaveEvent(event);
    }

    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        if (underMouse()) {
            painter.fillRect(rect(), QColor(255, 255, 255, 28));
        }

        QPen pen(QColor(210, 210, 210));
        pen.setWidthF(1.3);
        painter.setPen(pen);
        painter.setBrush(Qt::NoBrush);

        const QPointF c = rect().center();

        if (m_glyph == Glyph::Folder) {
            QPainterPath path;
            path.moveTo(c.x() - 7, c.y() - 3);
            path.lineTo(c.x() - 3, c.y() - 3);
            path.lineTo(c.x() - 1, c.y() - 5);
            path.lineTo(c.x() + 7, c.y() - 5);
            path.lineTo(c.x() + 7, c.y() + 5);
            path.lineTo(c.x() - 7, c.y() + 5);
            path.closeSubpath();
            painter.drawPath(path);
        } else {
            painter.drawEllipse(c, 5.5, 5.5);
            painter.drawEllipse(c, 1.8, 1.8);
        }
    }

private:
    Glyph m_glyph;
};

}

TitleBar::TitleBar(QWidget* parent) : QWidget(parent) {
    setFixedHeight(40);
    setObjectName("titleBar");
    setAttribute(Qt::WA_StyledBackground, true);

    m_iconLabel = new QLabel(this);
    m_iconLabel->setPixmap(QPixmap(":/icon.png").scaled(18, 18, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    m_iconLabel->setFixedSize(18, 18);

    m_titleLabel = new QLabel("AUVIO", this);
    m_titleLabel->setObjectName("titleBarLabel");

    m_fileButton = new IconButton(Glyph::Folder, this);
    m_fileButton->setToolTip("Open file");

    m_settingsButton = new IconButton(Glyph::Settings, this);
    m_settingsButton->setToolTip("Settings");

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(14, 0, 14, 0);
    layout->setSpacing(0);
    layout->addWidget(m_iconLabel);
    layout->addSpacing(10);
    layout->addWidget(m_titleLabel);
    layout->addStretch();
    layout->addWidget(m_fileButton);
    layout->addWidget(m_settingsButton);

    connect(m_fileButton, &QPushButton::clicked, this, &TitleBar::openFileRequested);
    connect(m_settingsButton, &QPushButton::clicked, this, &TitleBar::openSettingsRequested);
}

void TitleBar::setTitleText(const QString& text) {
    m_titleLabel->setText(text);
}

}
