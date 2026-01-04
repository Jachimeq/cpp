#include "TreeModel.h"
#include <QDir>
#include <QFileInfo>
#include <QIcon>
#include <QApplication>
#include <QStyle>
#include <QFileIconProvider>
#include <QDebug>

TreeModel::TreeModel(QObject *parent)
    : QAbstractItemModel(parent)
    , m_rootItem(nullptr)
{
}

TreeModel::~TreeModel()
{
    delete m_rootItem;
}

void TreeModel::setRootPath(const QString& path)
{
    beginResetModel();

    delete m_rootItem;
    m_rootItem = nullptr;

    if (!path.isEmpty()) {
        m_rootItem = new TreeItem(QFileInfo(path));
        buildTree(m_rootItem, path);
    }

    endResetModel();
}

void TreeModel::buildTree(TreeItem* parent, const QString& path)
{
    QDir dir(path);
    QFileInfoList entries = dir.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);

    for (const QFileInfo& info : entries) {
        TreeItem* child = new TreeItem(info, parent);
        parent->appendChild(child);

        // Recursively build subdirectories
        if (info.isDir()) {
            buildTree(child, info.absoluteFilePath());
        }
    }
}

QModelIndex TreeModel::index(int row, int column, const QModelIndex& parent) const
{
    if (!hasIndex(row, column, parent)) {
        return QModelIndex();
    }

    TreeItem* parentItem = parent.isValid() ? static_cast<TreeItem*>(parent.internalPointer()) : m_rootItem;

    if (!parentItem) {
        return QModelIndex();
    }

    TreeItem* childItem = parentItem->child(row);
    if (childItem) {
        return createIndex(row, column, childItem);
    }

    return QModelIndex();
}

QModelIndex TreeModel::parent(const QModelIndex& index) const
{
    if (!index.isValid()) {
        return QModelIndex();
    }

    TreeItem* childItem = static_cast<TreeItem*>(index.internalPointer());
    TreeItem* parentItem = childItem->parent();

    if (parentItem == m_rootItem || !parentItem) {
        return QModelIndex();
    }

    return createIndex(parentItem->row(), 0, parentItem);
}

int TreeModel::rowCount(const QModelIndex& parent) const
{
    if (parent.column() > 0) {
        return 0;
    }

    TreeItem* parentItem = parent.isValid() ? static_cast<TreeItem*>(parent.internalPointer()) : m_rootItem;

    return parentItem ? parentItem->childCount() : 0;
}

int TreeModel::columnCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent)
    return 4; // Name, Size, Type, Modified
}

QVariant TreeModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid()) {
        return QVariant();
    }

    TreeItem* item = static_cast<TreeItem*>(index.internalPointer());

    if (role == Qt::DisplayRole) {
        switch (index.column()) {
            case 0: return item->fileName();
            case 1: return formatSize(item->size());
            case 2: return item->fileType();
            case 3: return item->lastModified().toString("yyyy-MM-dd hh:mm");
            default: return QVariant();
        }
    } else if (role == Qt::DecorationRole && index.column() == 0) {
        return item->icon();
    } else if (role == Qt::ToolTipRole) {
        return item->filePath();
    } else if (role == Qt::SizeHintRole) {
        return QSize(100, 24);
    }

    return QVariant();
}

QVariant TreeModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole) {
        switch (section) {
            case 0: return "Name";
            case 1: return "Size";
            case 2: return "Type";
            case 3: return "Modified";
            default: return QVariant();
        }
    }

    return QVariant();
}

Qt::ItemFlags TreeModel::flags(const QModelIndex& index) const
{
    if (!index.isValid()) {
        return Qt::NoItemFlags;
    }

    return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}

QString TreeModel::formatSize(qint64 bytes) const
{
    const QStringList units = {"B", "KB", "MB", "GB", "TB"};
    double size = bytes;
    int unitIndex = 0;

    while (size >= 1024.0 && unitIndex < units.size() - 1) {
        size /= 1024.0;
        unitIndex++;
    }

    return QString("%1 %2").arg(size, 0, 'f', unitIndex > 0 ? 1 : 0).arg(units[unitIndex]);
}

TreeItem* TreeModel::itemFromIndex(const QModelIndex& index) const
{
    if (!index.isValid()) {
        return nullptr;
    }
    return static_cast<TreeItem*>(index.internalPointer());
}

QModelIndex TreeModel::indexFromItem(TreeItem* item) const
{
    if (!item || item == m_rootItem) {
        return QModelIndex();
    }

    return createIndex(item->row(), 0, item);
}

// TreeItem implementation
TreeItem::TreeItem(const QFileInfo& info, TreeItem* parent)
    : m_fileInfo(info)
    , m_parent(parent)
    , m_size(0)
{
    calculateSize();
}

TreeItem::~TreeItem()
{
    qDeleteAll(m_children);
}

void TreeItem::appendChild(TreeItem* child)
{
    m_children.append(child);
}

TreeItem* TreeItem::child(int row) const
{
    if (row < 0 || row >= m_children.size()) {
        return nullptr;
    }
    return m_children.at(row);
}

int TreeItem::childCount() const
{
    return m_children.size();
}

int TreeItem::row() const
{
    if (m_parent) {
        return m_parent->m_children.indexOf(const_cast<TreeItem*>(this));
    }
    return 0;
}

TreeItem* TreeItem::parent() const
{
    return m_parent;
}

QString TreeItem::fileName() const
{
    return m_fileInfo.fileName();
}

QString TreeItem::filePath() const
{
    return m_fileInfo.absoluteFilePath();
}

QString TreeItem::fileType() const
{
    if (m_fileInfo.isDir()) {
        return "Folder";
    } else {
        return m_fileInfo.suffix().toUpper() + " File";
    }
}

QDateTime TreeItem::lastModified() const
{
    return m_fileInfo.lastModified();
}

qint64 TreeItem::size() const
{
    return m_size;
}

QIcon TreeItem::icon() const
{
    return QFileIconProvider().icon(m_fileInfo);
}

void TreeItem::calculateSize()
{
    if (m_fileInfo.isDir()) {
        QDir dir(m_fileInfo.absoluteFilePath());
        QFileInfoList entries = dir.entryInfoList(QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot);

        for (const QFileInfo& entry : entries) {
            if (entry.isDir()) {
                // For subdirectories, we could recursively calculate, but for performance
                // we'll just count the directory itself
                m_size += 4096; // Typical directory size
            } else {
                m_size += entry.size();
            }
        }
    } else {
        m_size = m_fileInfo.size();
    }
}