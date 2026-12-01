#pragma once

#include <QWidget>
#include <QString>

class QLabel;
class QPushButton;

namespace auvio {

class TitleBar : public QWidget {
    Q_OBJECT

public:
    explicit TitleBar(QWidget* parent = nullptr);

    void setTitleText(const QString& text);

signals:
    void openFileRequested();
    void openSettingsRequested();

private:
    QLabel* m_iconLabel;
    QLabel* m_titleLabel;
    QPushButton* m_fileButton;
    QPushButton* m_settingsButton;
};

}
