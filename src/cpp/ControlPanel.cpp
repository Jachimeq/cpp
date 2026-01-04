#include "ControlPanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QPushButton>
#include <QComboBox>
#include <QLabel>
#include <QProgressBar>
#include <QTextEdit>
#include <QSplitter>
#include <QFrame>
#include <QStyle>

ControlPanel::ControlPanel(QWidget* parent)
    : QWidget(parent)
{
    setupUI();
    setupConnections();
}

ControlPanel::~ControlPanel()
{
}

void ControlPanel::setupUI()
{
    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(10);

    // Load folder section
    auto* loadGroup = new QGroupBox("Load Folder");
    auto* loadLayout = new QVBoxLayout(loadGroup);

    m_loadButton = new QPushButton("Load Folder...");
    m_loadButton->setIcon(style()->standardIcon(QStyle::SP_DirIcon));
    loadLayout->addWidget(m_loadButton);

    m_currentPathLabel = new QLabel("No folder loaded");
    m_currentPathLabel->setWordWrap(true);
    m_currentPathLabel->setStyleSheet("font-style: italic; color: #666;");
    loadLayout->addWidget(m_currentPathLabel);

    layout->addWidget(loadGroup);

    // Classification section
    auto* classifyGroup = new QGroupBox("AI Classification");
    auto* classifyLayout = new QVBoxLayout(classifyGroup);

    auto* classifyButtonLayout = new QHBoxLayout();
    m_classifySelectedButton = new QPushButton("Classify Selected");
    m_classifySelectedButton->setIcon(style()->standardIcon(QStyle::SP_ComputerIcon));
    m_classifySelectedButton->setEnabled(false);
    classifyButtonLayout->addWidget(m_classifySelectedButton);

    m_classifyAllButton = new QPushButton("Classify All");
    m_classifyAllButton->setIcon(style()->standardIcon(QStyle::SP_ComputerIcon));
    m_classifyAllButton->setEnabled(false);
    classifyButtonLayout->addWidget(m_classifyAllButton);

    classifyLayout->addLayout(classifyButtonLayout);

    m_classificationStatus = new QLabel("Ready for classification");
    m_classificationStatus->setStyleSheet("font-style: italic; color: #666;");
    classifyLayout->addWidget(m_classificationStatus);

    layout->addWidget(classifyGroup);

    // Audit section
    auto* auditGroup = new QGroupBox("Folder Audit");
    auto* auditLayout = new QVBoxLayout(auditGroup);

    m_auditButton = new QPushButton("Run Audit");
    m_auditButton->setIcon(style()->standardIcon(QStyle::SP_MessageBoxInformation));
    m_auditButton->setEnabled(false);
    auditLayout->addWidget(m_auditButton);

    m_auditStatus = new QLabel("Ready for audit");
    m_auditStatus->setStyleSheet("font-style: italic; color: #666;");
    auditLayout->addWidget(m_auditStatus);

    layout->addWidget(auditGroup);

    // Templates section
    auto* templateGroup = new QGroupBox("Templates");
    auto* templateLayout = new QVBoxLayout(templateGroup);

    m_templateCombo = new QComboBox();
    m_templateCombo->addItem("Select Template...", "");
    m_templateCombo->setEnabled(false);
    templateLayout->addWidget(m_templateCombo);

    auto* templateButtonLayout = new QHBoxLayout();
    m_applyTemplateButton = new QPushButton("Apply");
    m_applyTemplateButton->setIcon(style()->standardIcon(QStyle::SP_ArrowRight));
    m_applyTemplateButton->setEnabled(false);
    templateButtonLayout->addWidget(m_applyTemplateButton);

    m_previewTemplateButton = new QPushButton("Preview");
    m_previewTemplateButton->setIcon(style()->standardIcon(QStyle::SP_FileDialogInfoView));
    m_previewTemplateButton->setEnabled(false);
    templateButtonLayout->addWidget(m_previewTemplateButton);

    templateLayout->addLayout(templateButtonLayout);

    layout->addWidget(templateGroup);

    // Progress section
    auto* progressGroup = new QGroupBox("Progress");
    auto* progressLayout = new QVBoxLayout(progressGroup);

    m_progressBar = new QProgressBar();
    m_progressBar->setVisible(false);
    progressLayout->addWidget(m_progressBar);

    m_progressLabel = new QLabel("Idle");
    progressLayout->addWidget(m_progressLabel);

    layout->addWidget(progressGroup);

    // Add stretch to push everything to the top
    layout->addStretch();
}

void ControlPanel::setupConnections()
{
    connect(m_loadButton, &QPushButton::clicked, this, &ControlPanel::onLoadClicked);
    connect(m_classifySelectedButton, &QPushButton::clicked, this, &ControlPanel::onClassifySelectedClicked);
    connect(m_classifyAllButton, &QPushButton::clicked, this, &ControlPanel::onClassifyAllClicked);
    connect(m_auditButton, &QPushButton::clicked, this, &ControlPanel::onAuditClicked);
    connect(m_applyTemplateButton, &QPushButton::clicked, this, &ControlPanel::onApplyTemplateClicked);
    connect(m_previewTemplateButton, &QPushButton::clicked, this, &ControlPanel::onPreviewTemplateClicked);
    connect(m_templateCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ControlPanel::onTemplateChanged);
}

void ControlPanel::setCurrentPath(const QString& path)
{
    m_currentPath = path;
    if (path.isEmpty()) {
        m_currentPathLabel->setText("No folder loaded");
        enableControls(false);
    } else {
        m_currentPathLabel->setText(path);
        enableControls(true);
    }
}

void ControlPanel::setTemplates(const QList<FolderTemplate>& templates)
{
    m_templates = templates;
    m_templateCombo->clear();
    m_templateCombo->addItem("Select Template...", "");

    for (int i = 0; i < templates.size(); ++i) {
        const FolderTemplate& template_ = templates.at(i);
        m_templateCombo->addItem(template_.name, template_.id);
    }

    m_templateCombo->setEnabled(!templates.isEmpty());
}

void ControlPanel::setProgress(int percentage, const QString& message)
{
    m_progressBar->setVisible(percentage > 0 && percentage < 100);
    m_progressBar->setValue(percentage);
    m_progressLabel->setText(message);
}

void ControlPanel::setClassificationStatus(const QString& status)
{
    m_classificationStatus->setText(status);
}

void ControlPanel::setAuditStatus(const QString& status)
{
    m_auditStatus->setText(status);
}

void ControlPanel::enableControls(bool enabled)
{
    m_classifySelectedButton->setEnabled(enabled);
    m_classifyAllButton->setEnabled(enabled);
    m_auditButton->setEnabled(enabled);
    m_templateCombo->setEnabled(enabled && !m_templates.isEmpty());
    m_applyTemplateButton->setEnabled(enabled && m_templateCombo->currentIndex() > 0);
    m_previewTemplateButton->setEnabled(enabled && m_templateCombo->currentIndex() > 0);
}

void ControlPanel::onLoadClicked()
{
    emit loadFolderRequested();
}

void ControlPanel::onClassifySelectedClicked()
{
    emit classifyRequested();
}

void ControlPanel::onClassifyAllClicked()
{
    emit classifyAllRequested();
}

void ControlPanel::onAuditClicked()
{
    emit auditRequested();
}

void ControlPanel::onApplyTemplateClicked()
{
    QString templateId = m_templateCombo->currentData().toString();
    if (!templateId.isEmpty()) {
        emit templateApplied(templateId);
    }
}

void ControlPanel::onPreviewTemplateClicked()
{
    QString templateId = m_templateCombo->currentData().toString();
    if (!templateId.isEmpty()) {
        emit templatePreviewed(templateId);
    }
}

void ControlPanel::onTemplateChanged(int index)
{
    bool hasSelection = index > 0;
    m_applyTemplateButton->setEnabled(hasSelection);
    m_previewTemplateButton->setEnabled(hasSelection);
}