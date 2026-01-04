#include "SettingsDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QTabWidget>
#include <QGroupBox>
#include <QCheckBox>
#include <QComboBox>
#include <QSpinBox>
#include <QLabel>
#include <QPushButton>
#include <QThread>
#include <QDialogButtonBox>
#include <QStyle>

SettingsDialog::SettingsDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Settings");
    setModal(true);
    setMinimumSize(500, 400);
    resize(600, 500);

    setupUI();
    loadCurrentSettings();
}

SettingsDialog::~SettingsDialog()
{
}

void SettingsDialog::setupUI()
{
    auto* layout = new QVBoxLayout(this);

    // Tab widget
    m_tabWidget = new QTabWidget();
    layout->addWidget(m_tabWidget);

    // General tab
    auto* generalTab = new QWidget();
    setupGeneralTab(generalTab);
    m_tabWidget->addTab(generalTab, "General");

    // Classification tab
    auto* classificationTab = new QWidget();
    setupClassificationTab(classificationTab);
    m_tabWidget->addTab(classificationTab, "AI Classification");

    // UI tab
    auto* uiTab = new QWidget();
    setupUITab(uiTab);
    m_tabWidget->addTab(uiTab, "Interface");

    // Performance tab
    auto* performanceTab = new QWidget();
    setupPerformanceTab(performanceTab);
    m_tabWidget->addTab(performanceTab, "Performance");

    // Buttons
    auto* buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel | QDialogButtonBox::Apply);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(buttonBox->button(QDialogButtonBox::Apply), &QPushButton::clicked, this, &SettingsDialog::onApply);
    layout->addWidget(buttonBox);
}

void SettingsDialog::setupGeneralTab(QWidget* tab)
{
    auto* layout = new QVBoxLayout(tab);

    // Scanning options
    auto* scanningGroup = new QGroupBox("Scanning");
    auto* scanningLayout = new QFormLayout(scanningGroup);

    m_maxScanDepthSpin = new QSpinBox();
    m_maxScanDepthSpin->setRange(1, 50);
    m_maxScanDepthSpin->setValue(10);
    scanningLayout->addRow("Maximum scan depth:", m_maxScanDepthSpin);

    m_showHiddenFilesCheck = new QCheckBox("Show hidden files and folders");
    scanningLayout->addRow(m_showHiddenFilesCheck);

    layout->addWidget(scanningGroup);

    // Behavior options
    auto* behaviorGroup = new QGroupBox("Behavior");
    auto* behaviorLayout = new QFormLayout(behaviorGroup);

    m_autoSaveCheck = new QCheckBox("Auto-save settings");
    m_autoSaveCheck->setChecked(true);
    behaviorLayout->addRow(m_autoSaveCheck);

    m_enableAuditOnLoadCheck = new QCheckBox("Run audit automatically when loading folders");
    behaviorLayout->addRow(m_enableAuditOnLoadCheck);

    layout->addWidget(behaviorGroup);

    layout->addStretch();
}

void SettingsDialog::setupClassificationTab(QWidget* tab)
{
    auto* layout = new QVBoxLayout(tab);

    // AI Classification options
    auto* aiGroup = new QGroupBox("AI Classification");
    auto* aiLayout = new QFormLayout(aiGroup);

    m_enableAIClassificationCheck = new QCheckBox("Enable AI-powered classification");
    m_enableAIClassificationCheck->setChecked(true);
    aiLayout->addRow(m_enableAIClassificationCheck);

    m_classificationThresholdSpin = new QSpinBox();
    m_classificationThresholdSpin->setRange(1, 100);
    m_classificationThresholdSpin->setValue(50);
    m_classificationThresholdSpin->setSuffix("%");
    aiLayout->addRow("Classification confidence threshold:", m_classificationThresholdSpin);

    layout->addWidget(aiGroup);

    // Custom categories
    auto* categoriesGroup = new QGroupBox("Custom Categories");
    auto* categoriesLayout = new QVBoxLayout(categoriesGroup);

    categoriesLayout->addWidget(new QLabel("Custom categories will be available in future versions."));
    categoriesLayout->addStretch();

    layout->addWidget(categoriesGroup);

    layout->addStretch();
}

void SettingsDialog::setupUITab(QWidget* tab)
{
    auto* layout = new QVBoxLayout(tab);

    // Appearance options
    auto* appearanceGroup = new QGroupBox("Appearance");
    auto* appearanceLayout = new QFormLayout(appearanceGroup);

    m_themeCombo = new QComboBox();
    m_themeCombo->addItems({"System", "Light", "Dark"});
    appearanceLayout->addRow("Theme:", m_themeCombo);

    m_fontSizeSpin = new QSpinBox();
    m_fontSizeSpin->setRange(8, 24);
    m_fontSizeSpin->setValue(10);
    appearanceLayout->addRow("Font size:", m_fontSizeSpin);

    layout->addWidget(appearanceGroup);

    // Language options
    auto* languageGroup = new QGroupBox("Language");
    auto* languageLayout = new QFormLayout(languageGroup);

    m_languageCombo = new QComboBox();
    m_languageCombo->addItems({"English", "Polish", "Spanish", "French", "German"});
    languageLayout->addRow("Interface language:", m_languageCombo);

    layout->addWidget(languageGroup);

    layout->addStretch();
}

void SettingsDialog::setupPerformanceTab(QWidget* tab)
{
    auto* layout = new QVBoxLayout(tab);

    // Threading options
    auto* threadingGroup = new QGroupBox("Threading");
    auto* threadingLayout = new QFormLayout(threadingGroup);

    m_threadCountSpin = new QSpinBox();
    m_threadCountSpin->setRange(1, QThread::idealThreadCount() * 2);
    m_threadCountSpin->setValue(QThread::idealThreadCount());
    threadingLayout->addRow("Number of threads:", m_threadCountSpin);

    layout->addWidget(threadingGroup);

    // Caching options
    auto* cacheGroup = new QGroupBox("Caching");
    auto* cacheLayout = new QFormLayout(cacheGroup);

    m_cacheSizeSpin = new QSpinBox();
    m_cacheSizeSpin->setRange(10, 1000);
    m_cacheSizeSpin->setValue(100);
    m_cacheSizeSpin->setSuffix(" items");
    cacheLayout->addRow("Cache size:", m_cacheSizeSpin);

    layout->addWidget(cacheGroup);

    layout->addStretch();
}

void SettingsDialog::loadCurrentSettings()
{
    // This would load from SettingsManager in a real implementation
    // For now, just set some defaults
}

void SettingsDialog::saveSettings()
{
    // This would save to SettingsManager in a real implementation
    emit settingsChanged();
}

void SettingsDialog::onApply()
{
    saveSettings();
}