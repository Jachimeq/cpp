#pragma once

#include <QDialog>

class QLabel;
class QProgressBar;
class QPushButton;

class ProgressDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ProgressDialog(QWidget* parent = nullptr);
    ~ProgressDialog();

    void setProgress(int percentage, const QString& message);
    void setLabelText(const QString& text);
    void setRange(int minimum, int maximum);
    void setValue(int value);

signals:
    void cancelled();

private slots:
    void onCancelClicked();

private:
    void setupUI();

    QLabel* m_titleLabel;
    QProgressBar* m_progressBar;
    QLabel* m_messageLabel;
    QPushButton* m_cancelButton;
};