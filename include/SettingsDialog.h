#pragma once

#include <QDialog>

class QTabWidget;
class QCheckBox;
class QComboBox;
class QSpinBox;

class SettingsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SettingsDialog(QWidget* parent = nullptr);
    ~SettingsDialog();

signals:
    void settingsChanged();

private slots:
    void onApply();

private:
    void setupUI();
    void setupGeneralTab(QWidget* tab);
    void setupClassificationTab(QWidget* tab);
    void setupUITab(QWidget* tab);
    void setupPerformanceTab(QWidget* tab);
    void loadCurrentSettings();
    void saveSettings();

    QTabWidget* m_tabWidget;

    // General tab
    QSpinBox* m_maxScanDepthSpin;
    QCheckBox* m_showHiddenFilesCheck;
    QCheckBox* m_autoSaveCheck;
    QCheckBox* m_enableAuditOnLoadCheck;

    // Classification tab
    QCheckBox* m_enableAIClassificationCheck;
    QSpinBox* m_classificationThresholdSpin;

    // UI tab
    QComboBox* m_themeCombo;
    QSpinBox* m_fontSizeSpin;
    QComboBox* m_languageCombo;

    // Performance tab
    QSpinBox* m_threadCountSpin;
    QSpinBox* m_cacheSizeSpin;
};