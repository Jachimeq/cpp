#include "FolderTreeWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTreeView>
#include <QHeaderView>
#include <QAction>
#include <QMenu>
#include <QContextMenuEvent>
#include <QApplication>
#include <QClipboard>
#include <QDesktopServices>
#include <QUrl>
#include <QDebug>

FolderTreeWidget::FolderTreeWidget(TreeModel* model, QWidget* parent)
    : QWidget(parent)
    , m_model(model)
{
    setupUI();
    setupConnections();
}

FolderTreeWidget::~FolderTreeWidget()
{
}

void FolderTreeWidget::setupUI()
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    // Create tree view
    m_treeView = new QTreeView(this);
    m_treeView->setModel(m_model);
    m_treeView->setSelectionMode(QAbstractItemView::ExtendedSelection);
    m_treeView->setAlternatingRowColors(true);
    m_treeView->setSortingEnabled(true);
    m_treeView->setUniformRowHeights(true);
    m_treeView->setExpandsOnDoubleClick(true);

    // Configure headers
    QHeaderView* header = m_treeView->header();
    header->setStretchLastSection(true);
    header->setSectionResizeMode(0, QHeaderView::Stretch);
    header->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(3, QHeaderView::ResizeToContents);

    layout->addWidget(m_treeView);

    // Setup context menu
    setupContextMenu();
}

void FolderTreeWidget::setupConnections()
{
    connect(m_treeView->selectionModel(), &QItemSelectionModel::selectionChanged,
            this, &FolderTreeWidget::onSelectionChanged);

    connect(m_treeView, &QTreeView::doubleClicked,
            this, &FolderTreeWidget::onDoubleClicked);
}

void FolderTreeWidget::setupContextMenu()
{
    m_treeView->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_treeView, &QTreeView::customContextMenuRequested,
            this, &FolderTreeWidget::onContextMenuRequested);

    // Create actions
    m_openAction = new QAction("Open", this);
    m_openAction->setShortcut(QKeySequence::Open);
    connect(m_openAction, &QAction::triggered, this, &FolderTreeWidget::onOpen);

    m_openInExplorerAction = new QAction("Open in Explorer", this);
    connect(m_openInExplorerAction, &QAction::triggered, this, &FolderTreeWidget::onOpenInExplorer);

    m_copyPathAction = new QAction("Copy Path", this);
    m_copyPathAction->setShortcut(QKeySequence("Ctrl+Shift+C"));
    connect(m_copyPathAction, &QAction::triggered, this, &FolderTreeWidget::onCopyPath);

    m_copyNameAction = new QAction("Copy Name", this);
    connect(m_copyNameAction, &QAction::triggered, this, &FolderTreeWidget::onCopyName);

    m_expandAction = new QAction("Expand", this);
    connect(m_expandAction, &QAction::triggered, this, &FolderTreeWidget::onExpand);

    m_collapseAction = new QAction("Collapse", this);
    connect(m_collapseAction, &QAction::triggered, this, &FolderTreeWidget::onCollapse);

    m_expandAllAction = new QAction("Expand All", this);
    connect(m_expandAllAction, &QAction::triggered, this, &FolderTreeWidget::onExpandAll);

    m_collapseAllAction = new QAction("Collapse All", this);
    connect(m_collapseAllAction, &QAction::triggered, this, &FolderTreeWidget::onCollapseAll);
}

void FolderTreeWidget::onSelectionChanged(const QItemSelection& selected, const QItemSelection& deselected)
{
    Q_UNUSED(deselected)
    emit selectionChanged();
}

void FolderTreeWidget::onDoubleClicked(const QModelIndex& index)
{
    if (index.isValid()) {
        emit doubleClicked(index);
    }
}

void FolderTreeWidget::onContextMenuRequested(const QPoint& pos)
{
    QModelIndex index = m_treeView->indexAt(pos);
    if (!index.isValid()) {
        return;
    }

    QMenu menu(this);

    // Add actions based on selection
    menu.addAction(m_openAction);
    menu.addAction(m_openInExplorerAction);
    menu.addSeparator();
    menu.addAction(m_copyPathAction);
    menu.addAction(m_copyNameAction);
    menu.addSeparator();

    // Add expand/collapse actions
    if (m_treeView->isExpanded(index)) {
        menu.addAction(m_collapseAction);
    } else {
        menu.addAction(m_expandAction);
    }

    menu.addAction(m_expandAllAction);
    menu.addAction(m_collapseAllAction);

    menu.exec(m_treeView->viewport()->mapToGlobal(pos));
}

void FolderTreeWidget::onOpen()
{
    QModelIndexList selected = m_treeView->selectionModel()->selectedIndexes();
    if (selected.isEmpty()) return;

    // Get the first selected item
    QModelIndex index = selected.first();
    TreeItem* item = m_model->itemFromIndex(index);
    if (!item) return;

    // Open folder in explorer
    QDesktopServices::openUrl(QUrl::fromLocalFile(item->filePath()));
}

void FolderTreeWidget::onOpenInExplorer()
{
    onOpen(); // Same as open for now
}

void FolderTreeWidget::onCopyPath()
{
    QModelIndexList selected = m_treeView->selectionModel()->selectedIndexes();
    if (selected.isEmpty()) return;

    QModelIndex index = selected.first();
    TreeItem* item = m_model->itemFromIndex(index);
    if (!item) return;

    QApplication::clipboard()->setText(item->filePath());
}

void FolderTreeWidget::onCopyName()
{
    QModelIndexList selected = m_treeView->selectionModel()->selectedIndexes();
    if (selected.isEmpty()) return;

    QModelIndex index = selected.first();
    TreeItem* item = m_model->itemFromIndex(index);
    if (!item) return;

    QApplication::clipboard()->setText(item->fileName());
}

void FolderTreeWidget::onExpand()
{
    QModelIndexList selected = m_treeView->selectionModel()->selectedIndexes();
    for (const QModelIndex& index : selected) {
        m_treeView->expand(index);
    }
}

void FolderTreeWidget::onCollapse()
{
    QModelIndexList selected = m_treeView->selectionModel()->selectedIndexes();
    for (const QModelIndex& index : selected) {
        m_treeView->collapse(index);
    }
}

void FolderTreeWidget::onExpandAll()
{
    m_treeView->expandAll();
}

void FolderTreeWidget::onCollapseAll()
{
    m_treeView->collapseAll();
}

void FolderTreeWidget::selectAll()
{
    m_treeView->selectAll();
}

void FolderTreeWidget::clearSelection()
{
    m_treeView->clearSelection();
}

QModelIndexList FolderTreeWidget::selectedIndexes() const
{
    return m_treeView->selectionModel()->selectedIndexes();
}

QItemSelectionModel* FolderTreeWidget::selectionModel() const
{
    return m_treeView->selectionModel();
}

void FolderTreeWidget::expandAll()
{
    m_treeView->expandAll();
}

void FolderTreeWidget::collapseAll()
{
    m_treeView->collapseAll();
}