#pragma once

#include <QMainWindow>
#include <QSplitter>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QTreeView>
#include <QTableView>
#include <QListView>
#include <QLineEdit>
#include <QPushButton>
#include <QProgressBar>
#include <QStatusBar>
#include <QMenuBar>
#include <QAction>
#include <QLabel>
#include <QComboBox>
#include <QCheckBox>
#include <QTextEdit>
#include <QTabWidget>
#include <QSystemTrayIcon>
#include <QTimer>

#include "TreeModel.h"
#include "FileSystemScanner.h"
#include "FolderClassifier.h"
#include "SettingsManager.h"
#include "AuditEngine.h"
#include "FolderTreeWidget.h"
#include "ControlPanel.h"
#include "SearchWidget.h"
#include "SettingsDialog.h"
#include "ProgressDialog.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void closeEvent(QCloseEvent *event) override;
    void showEvent(QShowEvent *event) override;

private slots:
    // File operations
    void onLoadFolder();
    void onExportTree();
    void onImportTree();

    // View operations
    void onToggleStats(bool checked);
    void onToggleHistory(bool checked);
    void onToggleSearch(bool checked);
    void onToggleSettings();

    // Tree operations
    void onExpandAll();
    void onCollapseAll();
    void onSelectAll();
    void onClearSelection();

    // Classification
    void onClassifySelected();
    void onClassifyAll();
    void onStopClassification();

    // Audit
    void onRunAudit();
    void onApplyAuditFinding(const QString& findingId);

    // Templates
    void onApplyTemplate(const QString& templateId);
    void onPreviewTemplate(const QString& templateId);

    // Settings
    void onSettingsChanged();

    // Search and filter
    void onSearchTextChanged(const QString& text);
    void onFiltersChanged();

    // Progress and status
    void onOperationProgress(int percentage, const QString& message);
    void onOperationCompleted();
    void onOperationError(const QString& error);

    // Tree events
    void onTreeSelectionChanged();
    void onTreeDoubleClicked(const QModelIndex& index);

private:
    void setupUI();
    void setupMenus();
    void setupStatusBar();
    void setupTrayIcon();
    void loadSettings();
    void saveSettings();
    void updateWindowTitle();
    void updateStatusBar();
    void showProgressDialog(const QString& title, const QString& message);
    void hideProgressDialog();

    // UI Components
    QWidget* m_centralWidget;
    QSplitter* m_mainSplitter;
    QSplitter* m_rightSplitter;

    // Tree view
    FolderTreeWidget* m_treeWidget;

    // Control panels
    ControlPanel* m_controlPanel;
    SearchWidget* m_searchWidget;

    // Status and progress
    QProgressBar* m_progressBar;
    QLabel* m_statusLabel;
    QLabel* m_statsLabel;
    ProgressDialog* m_progressDialog;

    // Settings
    SettingsDialog* m_settingsDialog;

    // Core components
    TreeModel* m_treeModel;
    FileSystemScanner* m_scanner;
    FolderClassifier* m_classifier;
    SettingsManager* m_settingsManager;
    AuditEngine* m_auditEngine;

    // State
    QString m_currentPath;
    bool m_isClassifying = false;
    bool m_isScanning = false;
    int m_selectedCount = 0;

    // Tray icon
    QSystemTrayIcon* m_trayIcon;

    // Timers
    QTimer* m_autoSaveTimer;
};