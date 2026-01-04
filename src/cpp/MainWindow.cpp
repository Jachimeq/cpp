#include "MainWindow.h"
#include <QApplication>
#include <QDesktopServices>
#include <QFileDialog>
#include <QMessageBox>
#include <QInputDialog>
#include <QProgressDialog>
#include <QSystemTrayIcon>
#include <QMenu>
#include <QAction>
#include <QCloseEvent>
#include <QShowEvent>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSplitter>
#include <QStatusBar>
#include <QMenuBar>
#include <QToolBar>
#include <QDir>
#include <QStandardPaths>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QThread>
#include <QFuture>
#include <QtConcurrent/QtConcurrent>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_treeModel(new TreeModel(this))
    , m_scanner(new FileSystemScanner(this))
    , m_classifier(new FolderClassifier(this))
    , m_settingsManager(new SettingsManager(this))
    , m_auditEngine(new AuditEngine(this))
    , m_progressDialog(nullptr)
    , m_settingsDialog(nullptr)
    , m_trayIcon(nullptr)
    , m_autoSaveTimer(new QTimer(this))
{
    setWindowTitle("FolderTree Pro");
    setMinimumSize(1200, 800);
    resize(1400, 900);

    // Setup UI
    setupUI();
    setupMenus();
    setupStatusBar();
    setupTrayIcon();

    // Load settings
    loadSettings();

    // Connect signals
    connect(m_scanner, &FileSystemScanner::progress, this, &MainWindow::onOperationProgress);
    connect(m_scanner, &FileSystemScanner::finished, this, &MainWindow::onOperationCompleted);
    connect(m_scanner, &FileSystemScanner::error, this, &MainWindow::onOperationError);

    connect(m_classifier, &FolderClassifier::progress, this, &MainWindow::onOperationProgress);
    connect(m_classifier, &FolderClassifier::finished, this, &MainWindow::onOperationCompleted);
    connect(m_classifier, &FolderClassifier::error, this, &MainWindow::onOperationError);

    connect(m_auditEngine, &AuditEngine::progress, this, &MainWindow::onOperationProgress);
    connect(m_auditEngine, &AuditEngine::finished, this, &MainWindow::onOperationCompleted);
    connect(m_auditEngine, &AuditEngine::error, this, &MainWindow::onOperationError);

    connect(m_treeWidget, &FolderTreeWidget::selectionChanged, this, &MainWindow::onTreeSelectionChanged);
    connect(m_treeWidget, &FolderTreeWidget::doubleClicked, this, &MainWindow::onTreeDoubleClicked);

    connect(m_controlPanel, &ControlPanel::loadFolderRequested, this, &MainWindow::onLoadFolder);
    connect(m_controlPanel, &ControlPanel::classifyRequested, this, &MainWindow::onClassifySelected);
    connect(m_controlPanel, &ControlPanel::auditRequested, this, &MainWindow::onRunAudit);
    connect(m_controlPanel, &ControlPanel::templateApplied, this, &MainWindow::onApplyTemplate);

    connect(m_searchWidget, &SearchWidget::searchChanged, this, &MainWindow::onSearchTextChanged);
    connect(m_searchWidget, &SearchWidget::filtersChanged, this, &MainWindow::onFiltersChanged);

    // Auto-save timer
    connect(m_autoSaveTimer, &QTimer::timeout, this, &MainWindow::saveSettings);
    m_autoSaveTimer->start(30000); // Auto-save every 30 seconds

    updateWindowTitle();
    updateStatusBar();
}

MainWindow::~MainWindow()
{
    m_autoSaveTimer->stop();
    saveSettings();
}

void MainWindow::setupUI()
{
    m_centralWidget = new QWidget;
    setCentralWidget(m_centralWidget);

    // Create main layout
    auto* mainLayout = new QHBoxLayout(m_centralWidget);
    mainLayout->setContentsMargins(5, 5, 5, 5);
    mainLayout->setSpacing(5);

    // Create main splitter
    m_mainSplitter = new QSplitter(Qt::Horizontal);
    mainLayout->addWidget(m_mainSplitter);

    // Left side - Tree view
    m_treeWidget = new FolderTreeWidget(m_treeModel);
    m_mainSplitter->addWidget(m_treeWidget);

    // Right side - Control panels
    auto* rightWidget = new QWidget;
    auto* rightLayout = new QVBoxLayout(rightWidget);
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->setSpacing(5);

    // Control panel
    m_controlPanel = new ControlPanel;
    rightLayout->addWidget(m_controlPanel);

    // Search widget
    m_searchWidget = new SearchWidget;
    rightLayout->addWidget(m_searchWidget);

    // Spacer
    rightLayout->addStretch();

    m_mainSplitter->addWidget(rightWidget);

    // Set splitter proportions
    m_mainSplitter->setStretchFactor(0, 3);
    m_mainSplitter->setStretchFactor(1, 1);
    m_mainSplitter->setSizes({800, 400});
}

void MainWindow::setupMenus()
{
    // File menu
    auto* fileMenu = menuBar()->addMenu("&File");

    auto* loadAction = fileMenu->addAction("&Load Folder...");
    loadAction->setShortcut(QKeySequence::Open);
    connect(loadAction, &QAction::triggered, this, &MainWindow::onLoadFolder);

    fileMenu->addSeparator();

    auto* exportAction = fileMenu->addAction("&Export Tree...");
    connect(exportAction, &QAction::triggered, this, &MainWindow::onExportTree);

    auto* importAction = fileMenu->addAction("&Import Tree...");
    connect(importAction, &QAction::triggered, this, &MainWindow::onImportTree);

    fileMenu->addSeparator();

    auto* exitAction = fileMenu->addAction("E&xit");
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    // Edit menu
    auto* editMenu = menuBar()->addMenu("&Edit");

    auto* settingsAction = editMenu->addAction("&Settings...");
    settingsAction->setShortcut(QKeySequence("Ctrl+,"));
    connect(settingsAction, &QAction::triggered, this, &MainWindow::onToggleSettings);

    // View menu
    auto* viewMenu = menuBar()->addMenu("&View");

    auto* expandAllAction = viewMenu->addAction("&Expand All");
    expandAllAction->setShortcut(QKeySequence("Ctrl+E"));
    connect(expandAllAction, &QAction::triggered, this, &MainWindow::onExpandAll);

    auto* collapseAllAction = viewMenu->addAction("&Collapse All");
    collapseAllAction->setShortcut(QKeySequence("Ctrl+W"));
    connect(collapseAllAction, &QAction::triggered, this, &MainWindow::onCollapseAll);

    viewMenu->addSeparator();

    auto* selectAllAction = viewMenu->addAction("&Select All");
    selectAllAction->setShortcut(QKeySequence::SelectAll);
    connect(selectAllAction, &QAction::triggered, this, &MainWindow::onSelectAll);

    auto* clearSelectionAction = viewMenu->addAction("&Clear Selection");
    clearSelectionAction->setShortcut(QKeySequence("Ctrl+D"));
    connect(clearSelectionAction, &QAction::triggered, this, &MainWindow::onClearSelection);

    // Tools menu
    auto* toolsMenu = menuBar()->addMenu("&Tools");

    auto* classifyAction = toolsMenu->addAction("&Classify Selected");
    classifyAction->setShortcut(QKeySequence("Ctrl+T"));
    connect(classifyAction, &QAction::triggered, this, &MainWindow::onClassifySelected);

    auto* classifyAllAction = toolsMenu->addAction("Classify &All");
    classifyAllAction->setShortcut(QKeySequence("Ctrl+Shift+T"));
    connect(classifyAllAction, &QAction::triggered, this, &MainWindow::onClassifyAll);

    auto* auditAction = toolsMenu->addAction("&Run Audit");
    auditAction->setShortcut(QKeySequence("Ctrl+A"));
    connect(auditAction, &QAction::triggered, this, &MainWindow::onRunAudit);

    // Help menu
    auto* helpMenu = menuBar()->addMenu("&Help");

    auto* aboutAction = helpMenu->addAction("&About FolderTree Pro");
    connect(aboutAction, &QAction::triggered, [this]() {
        QMessageBox::about(this, "About FolderTree Pro",
            "FolderTree Pro v1.0.0\n\n"
            "AI-powered folder organization and classification tool.\n\n"
            "Built with C++, Rust, and Qt.");
    });
}

void MainWindow::setupStatusBar()
{
    m_statusLabel = new QLabel("Ready");
    statusBar()->addWidget(m_statusLabel);

    statusBar()->addPermanentWidget(new QLabel("|"));

    m_statsLabel = new QLabel("No folder loaded");
    statusBar()->addPermanentWidget(m_statsLabel);

    statusBar()->addPermanentWidget(new QLabel("|"));

    m_progressBar = new QProgressBar;
    m_progressBar->setVisible(false);
    m_progressBar->setMaximumWidth(200);
    statusBar()->addPermanentWidget(m_progressBar);
}

void MainWindow::setupTrayIcon()
{
    if (!QSystemTrayIcon::isSystemTrayAvailable()) {
        return;
    }

    m_trayIcon = new QSystemTrayIcon(this);
    m_trayIcon->setIcon(QIcon(":/icons/app.png"));
    m_trayIcon->setToolTip("FolderTree Pro");

    auto* trayMenu = new QMenu(this);
    trayMenu->addAction("&Show", this, &QWidget::showNormal);
    trayMenu->addAction("&Hide", this, &QWidget::hide);
    trayMenu->addSeparator();
    trayMenu->addAction("&Quit", qApp, &QApplication::quit);

    m_trayIcon->setContextMenu(trayMenu);
    m_trayIcon->show();

    connect(m_trayIcon, &QSystemTrayIcon::activated, [this](QSystemTrayIcon::ActivationReason reason) {
        if (reason == QSystemTrayIcon::DoubleClick) {
            showNormal();
            activateWindow();
        }
    });
}

void MainWindow::loadSettings()
{
    // Load window geometry and state
    QSettings settings;
    restoreGeometry(settings.value("geometry").toByteArray());
    restoreState(settings.value("windowState").toByteArray());

    // Load splitter sizes
    if (settings.contains("mainSplitter")) {
        m_mainSplitter->restoreState(settings.value("mainSplitter").toByteArray());
    }

    // Load app settings
    m_settingsManager->loadSettings();
}

void MainWindow::saveSettings()
{
    QSettings settings;
    settings.setValue("geometry", saveGeometry());
    settings.setValue("windowState", saveState());
    settings.setValue("mainSplitter", m_mainSplitter->saveState());

    m_settingsManager->saveSettings();
}

void MainWindow::updateWindowTitle()
{
    QString title = "FolderTree Pro";
    if (!m_currentPath.isEmpty()) {
        title += " - " + QFileInfo(m_currentPath).baseName();
    }
    setWindowTitle(title);
}

void MainWindow::updateStatusBar()
{
    if (m_currentPath.isEmpty()) {
        m_statsLabel->setText("No folder loaded");
    } else {
        int totalFolders = m_treeModel->rowCount();
        int selectedFolders = m_selectedCount;
        m_statsLabel->setText(QString("Folders: %1 | Selected: %2").arg(totalFolders).arg(selectedFolders));
    }
}

void MainWindow::showProgressDialog(const QString& title, const QString& message)
{
    if (!m_progressDialog) {
        m_progressDialog = new ProgressDialog(this);
    }
    m_progressDialog->setWindowTitle(title);
    m_progressDialog->setLabelText(message);
    m_progressDialog->setRange(0, 100);
    m_progressDialog->setValue(0);
    m_progressDialog->show();
}

void MainWindow::hideProgressDialog()
{
    if (m_progressDialog) {
        m_progressDialog->hide();
    }
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (m_trayIcon && m_trayIcon->isVisible()) {
        hide();
        event->ignore();
        m_trayIcon->showMessage("FolderTree Pro",
            "Application minimized to tray. Double-click to restore.",
            QSystemTrayIcon::Information, 2000);
    } else {
        saveSettings();
        event->accept();
    }
}

void MainWindow::showEvent(QShowEvent *event)
{
    QMainWindow::showEvent(event);
    updateStatusBar();
}

// Slot implementations
void MainWindow::onLoadFolder()
{
    QString dir = QFileDialog::getExistingDirectory(this, "Select Folder to Load",
        m_currentPath.isEmpty() ? QDir::homePath() : m_currentPath);

    if (dir.isEmpty()) return;

    m_currentPath = dir;
    showProgressDialog("Loading Folder", "Scanning directory structure...");

    m_scanner->scanDirectory(dir);
    updateWindowTitle();
}

void MainWindow::onExportTree()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Export Tree",
        QDir::homePath(), "JSON files (*.json);;CSV files (*.csv);;Markdown files (*.md)");

    if (fileName.isEmpty()) return;

    // TODO: Implement export functionality
    QMessageBox::information(this, "Export", "Export functionality will be implemented.");
}

void MainWindow::onImportTree()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Import Tree",
        QDir::homePath(), "JSON files (*.json)");

    if (fileName.isEmpty()) return;

    // TODO: Implement import functionality
    QMessageBox::information(this, "Import", "Import functionality will be implemented.");
}

void MainWindow::onToggleStats(bool checked)
{
    // TODO: Implement stats panel toggle
}

void MainWindow::onToggleHistory(bool checked)
{
    // TODO: Implement history panel toggle
}

void MainWindow::onToggleSearch(bool checked)
{
    m_searchWidget->setVisible(checked);
}

void MainWindow::onToggleSettings()
{
    if (!m_settingsDialog) {
        m_settingsDialog = new SettingsDialog(this);
        connect(m_settingsDialog, &SettingsDialog::settingsChanged, this, &MainWindow::onSettingsChanged);
    }
    m_settingsDialog->exec();
}

void MainWindow::onExpandAll()
{
    m_treeWidget->expandAll();
}

void MainWindow::onCollapseAll()
{
    m_treeWidget->collapseAll();
}

void MainWindow::onSelectAll()
{
    m_treeWidget->selectAll();
}

void MainWindow::onClearSelection()
{
    m_treeWidget->clearSelection();
}

void MainWindow::onClassifySelected()
{
    if (m_isClassifying) {
        onStopClassification();
        return;
    }

    auto selectedIndexes = m_treeWidget->selectionModel()->selectedIndexes();
    if (selectedIndexes.isEmpty()) {
        QMessageBox::information(this, "No Selection", "Please select folders to classify.");
        return;
    }

    m_isClassifying = true;
    showProgressDialog("Classification", "Analyzing selected folders...");

    // TODO: Implement classification for selected items
    QMessageBox::information(this, "Classification", "Classification functionality will be implemented.");
    m_isClassifying = false;
    hideProgressDialog();
}

void MainWindow::onClassifyAll()
{
    if (m_isClassifying) {
        onStopClassification();
        return;
    }

    if (m_treeModel->rowCount() == 0) {
        QMessageBox::information(this, "No Data", "Please load a folder first.");
        return;
    }

    m_isClassifying = true;
    showProgressDialog("Classification", "Analyzing all folders...");

    // TODO: Implement full classification
    QMessageBox::information(this, "Classification", "Full classification functionality will be implemented.");
    m_isClassifying = false;
    hideProgressDialog();
}

void MainWindow::onStopClassification()
{
    m_isClassifying = false;
    m_classifier->stop();
    hideProgressDialog();
    m_statusLabel->setText("Classification stopped");
}

void MainWindow::onRunAudit()
{
    if (m_treeModel->rowCount() == 0) {
        QMessageBox::information(this, "No Data", "Please load a folder first.");
        return;
    }

    showProgressDialog("Audit", "Analyzing folder structure...");

    // TODO: Implement audit functionality
    QMessageBox::information(this, "Audit", "Audit functionality will be implemented.");
    hideProgressDialog();
}

void MainWindow::onApplyAuditFinding(const QString& findingId)
{
    // TODO: Implement audit finding application
}

void MainWindow::onApplyTemplate(const QString& templateId)
{
    // TODO: Implement template application
    QMessageBox::information(this, "Template", "Template application will be implemented.");
}

void MainWindow::onPreviewTemplate(const QString& templateId)
{
    // TODO: Implement template preview
}

void MainWindow::onSettingsChanged()
{
    // Reload settings and update UI
    loadSettings();
}

void MainWindow::onSearchTextChanged(const QString& text)
{
    // TODO: Implement search functionality
}

void MainWindow::onFiltersChanged()
{
    // TODO: Implement filter functionality
}

void MainWindow::onOperationProgress(int percentage, const QString& message)
{
    if (m_progressDialog) {
        m_progressDialog->setValue(percentage);
        m_progressDialog->setLabelText(message);
    }
    m_progressBar->setValue(percentage);
    m_progressBar->setVisible(percentage > 0 && percentage < 100);
    m_statusLabel->setText(message);
}

void MainWindow::onOperationCompleted()
{
    hideProgressDialog();
    m_progressBar->setVisible(false);
    m_statusLabel->setText("Ready");
    updateStatusBar();
}

void MainWindow::onOperationError(const QString& error)
{
    hideProgressDialog();
    m_progressBar->setVisible(false);
    QMessageBox::critical(this, "Error", error);
    m_statusLabel->setText("Error occurred");
}

void MainWindow::onTreeSelectionChanged()
{
    auto selectedIndexes = m_treeWidget->selectionModel()->selectedIndexes();
    m_selectedCount = selectedIndexes.size();
    updateStatusBar();
}

void MainWindow::onTreeDoubleClicked(const QModelIndex& index)
{
    if (!index.isValid()) return;

    // TODO: Implement double-click behavior (open folder in explorer)
}