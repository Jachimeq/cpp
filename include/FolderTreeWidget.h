#pragma once

#include <QWidget>
#include <QTreeView>
#include <QModelIndex>
#include "TreeModel.h"

class QAction;
class QMenu;

class FolderTreeWidget : public QWidget
{
    Q_OBJECT

public:
    explicit FolderTreeWidget(TreeModel* model, QWidget* parent = nullptr);
    ~FolderTreeWidget();

    void selectAll();
    void clearSelection();
    QModelIndexList selectedIndexes() const;
    QItemSelectionModel* selectionModel() const;
    void expandAll();
    void collapseAll();

signals:
    void selectionChanged();
    void doubleClicked(const QModelIndex& index);

private slots:
    void onSelectionChanged(const QItemSelection& selected, const QItemSelection& deselected);
    void onDoubleClicked(const QModelIndex& index);
    void onContextMenuRequested(const QPoint& pos);

    void onOpen();
    void onOpenInExplorer();
    void onCopyPath();
    void onCopyName();
    void onExpand();
    void onCollapse();
    void onExpandAll();
    void onCollapseAll();

private:
    void setupUI();
    void setupConnections();
    void setupContextMenu();

    QTreeView* m_treeView;
    TreeModel* m_model;

    // Context menu actions
    QAction* m_openAction;
    QAction* m_openInExplorerAction;
    QAction* m_copyPathAction;
    QAction* m_copyNameAction;
    QAction* m_expandAction;
    QAction* m_collapseAction;
    QAction* m_expandAllAction;
    QAction* m_collapseAllAction;
};