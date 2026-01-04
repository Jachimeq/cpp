#include "ProgressDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QProgressBar>
#include <QPushButton>
#include <QDialogButtonBox>
#include <QStyle>

ProgressDialog::ProgressDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Progress");
    setModal(true);
    setFixedSize(400, 150);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    setupUI();
}

ProgressDialog::~ProgressDialog()
{
}

void ProgressDialog::setupUI()
{
    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(10);
    layout->setContentsMargins(20, 20, 20, 20);

    // Icon and title
    auto* titleLayout = new QHBoxLayout();
    QLabel* iconLabel = new QLabel();
    iconLabel->setPixmap(style()->standardPixmap(QStyle::SP_MessageBoxInformation));
    titleLayout->addWidget(iconLabel);

    m_titleLabel = new QLabel("Operation in Progress");
    m_titleLabel->setStyleSheet("font-weight: bold; font-size: 12px;");
    titleLayout->addWidget(m_titleLabel);
    titleLayout->addStretch();

    layout->addLayout(titleLayout);

    // Progress bar
    m_progressBar = new QProgressBar();
    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(0);
    layout->addWidget(m_progressBar);

    // Status message
    m_messageLabel = new QLabel("Initializing...");
    layout->addWidget(m_messageLabel);

    // Buttons
    auto* buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();

    m_cancelButton = new QPushButton("Cancel");
    m_cancelButton->setIcon(style()->standardIcon(QStyle::SP_DialogCancelButton));
    connect(m_cancelButton, &QPushButton::clicked, this, &ProgressDialog::onCancelClicked);
    buttonLayout->addWidget(m_cancelButton);

    layout->addLayout(buttonLayout);
}

void ProgressDialog::setProgress(int percentage, const QString& message)
{
    m_progressBar->setValue(percentage);
    m_messageLabel->setText(message);

    // Update title based on progress
    if (percentage >= 100) {
        m_titleLabel->setText("Operation Completed");
    } else if (percentage > 0) {
        m_titleLabel->setText("Operation in Progress");
    } else {
        m_titleLabel->setText("Starting Operation");
    }
}

void ProgressDialog::setLabelText(const QString& text)
{
    m_messageLabel->setText(text);
}

void ProgressDialog::setRange(int minimum, int maximum)
{
    m_progressBar->setRange(minimum, maximum);
}

void ProgressDialog::setValue(int value)
{
    m_progressBar->setValue(value);
}

void ProgressDialog::onCancelClicked()
{
    emit cancelled();
    reject();
}