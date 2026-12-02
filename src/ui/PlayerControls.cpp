#include "PlayerControls.h"

#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QStyle>
#include <QPainter>
#include <QPainterPath>

namespace auvio {

namespace {

enum class Glyph { Folder, Settings };

class IconButton : public QPushButton {
public:
    explicit IconButton(Glyph glyph, QWidget* parent) : QPushButton(parent), m_glyph(glyph) {
        setFixedSize(32, 32);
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
            painter.setBrush(QColor(255, 255, 255, 28));
            painter.setPen(Qt::NoPen);
            painter.drawEllipse(rect().adjusted(2, 2, -2, -2));
        }

        QPen pen(QColor(215, 215, 215));
        pen.setWidthF(1.4);
        painter.setPen(pen);
        painter.setBrush(Qt::NoBrush);

        const QPointF c = rect().center();

        if (m_glyph == Glyph::Folder) {
            QPainterPath tab;
            tab.moveTo(c.x() - 8, c.y() - 1);
            tab.lineTo(c.x() - 8, c.y() - 5);
            tab.lineTo(c.x() - 3, c.y() - 5);
            tab.lineTo(c.x() - 1, c.y() - 1);
            painter.drawPath(tab);
            painter.drawRoundedRect(QRectF(c.x() - 8, c.y() - 1, 16, 9), 1.5, 1.5);
        } else {
            painter.save();
            painter.translate(c);
            for (int i = 0; i < 8; ++i) {
                painter.drawRect(QRectF(-1.0, -7.5, 2.0, 2.5));
                painter.rotate(45.0);
            }
            painter.restore();

            painter.drawEllipse(c, 4.0, 4.0);
            painter.setBrush(pen.color());
            painter.drawEllipse(c, 1.2, 1.2);
        }
    }

private:
    Glyph m_glyph;
};

}

PlayerControls::PlayerControls(QWidget* parent) : QWidget(parent) {
    setAttribute(Qt::WA_StyledBackground, true);

    m_playPauseButton = new QPushButton(this);
    m_playPauseButton->setObjectName("playPauseButton");
    m_playPauseButton->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
    m_playPauseButton->setFixedSize(40, 40);

    m_seekSlider = new QSlider(Qt::Horizontal, this);
    m_seekSlider->setRange(0, 1000);

    m_volumeSlider = new QSlider(Qt::Horizontal, this);
    m_volumeSlider->setRange(0, 100);
    m_volumeSlider->setValue(100);
    m_volumeSlider->setFixedWidth(100);

    m_currentTimeLabel = new QLabel("00:00", this);
    m_durationLabel = new QLabel("00:00", this);

    m_fileButton = new IconButton(Glyph::Folder, this);
    m_fileButton->setToolTip("Open file");

    m_settingsButton = new IconButton(Glyph::Settings, this);
    m_settingsButton->setToolTip("Settings");

    auto* seekRow = new QHBoxLayout();
    seekRow->addWidget(m_currentTimeLabel);
    seekRow->addWidget(m_seekSlider);
    seekRow->addWidget(m_durationLabel);

    auto* controlsRow = new QHBoxLayout();
    controlsRow->addWidget(m_playPauseButton);
    controlsRow->addStretch();
    controlsRow->addWidget(new QLabel("Volume", this));
    controlsRow->addWidget(m_volumeSlider);
    controlsRow->addSpacing(16);
    controlsRow->addWidget(m_fileButton);
    controlsRow->addWidget(m_settingsButton);

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 10, 20, 16);
    mainLayout->setSpacing(8);
    mainLayout->addLayout(seekRow);
    mainLayout->addLayout(controlsRow);

    connect(m_playPauseButton, &QPushButton::clicked, this, &PlayerControls::playPauseClicked);
    connect(m_fileButton, &QPushButton::clicked, this, &PlayerControls::openFileRequested);
    connect(m_settingsButton, &QPushButton::clicked, this, &PlayerControls::openSettingsRequested);

    connect(m_seekSlider, &QSlider::sliderPressed, this, [this] { m_userIsSeeking = true; });
    connect(m_seekSlider, &QSlider::sliderReleased, this, [this] {
        m_userIsSeeking = false;
        emit seekRequested(static_cast<double>(m_seekSlider->value()) / m_seekSlider->maximum());
    });

    connect(m_volumeSlider, &QSlider::valueChanged, this, &PlayerControls::volumeChanged);
}

void PlayerControls::setPlaying(bool playing) {
    m_playPauseButton->setIcon(style()->standardIcon(playing ? QStyle::SP_MediaPause : QStyle::SP_MediaPlay));
}

void PlayerControls::setPosition(double currentSeconds, double durationSeconds) {
    if (m_userIsSeeking) return;

    if (durationSeconds > 0.0) {
        m_seekSlider->setValue(static_cast<int>((currentSeconds / durationSeconds) * m_seekSlider->maximum()));
    }

    m_currentTimeLabel->setText(formatTime(currentSeconds));
    m_durationLabel->setText(formatTime(durationSeconds));
}

void PlayerControls::setVolume(int percent) {
    m_volumeSlider->setValue(percent);
}

QString PlayerControls::formatTime(double seconds) const {
    const int total = static_cast<int>(seconds);
    return QString("%1:%2")
        .arg(total / 60, 2, 10, QChar('0'))
        .arg(total % 60, 2, 10, QChar('0'));
}

}
