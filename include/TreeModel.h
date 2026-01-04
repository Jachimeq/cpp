#pragma once

#include <QAbstractItemModel>
#include <QFileInfo>
#include <QIcon>
#include <QDateTime>
#include <QList>

class TreeItem
{
public:
    explicit TreeItem(const QFileInfo& info, TreeItem* parent = nullptr);
    ~TreeItem();

    void appendChild(TreeItem* child);
    TreeItem* child(int row) const;
    int childCount() const;
    int row() const;
    TreeItem* parent() const;

    QString fileName() const;
    QString filePath() const;
    QString fileType() const;
    QDateTime lastModified() const;
    qint64 size() const;
    QIcon icon() const;

private:
    void calculateSize();

    QFileInfo m_fileInfo;
    TreeItem* m_parent;
    QList<TreeItem*> m_children;
    qint64 m_size;
};

class TreeModel : public QAbstractItemModel
{
    Q_OBJECT

public:
    explicit TreeModel(QObject* parent = nullptr);
    ~TreeModel();

    void setRootPath(const QString& path);

    QModelIndex index(int row, int column, const QModelIndex& parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex& index) const override;
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex& index) const override;

    TreeItem* itemFromIndex(const QModelIndex& index) const;
    QModelIndex indexFromItem(TreeItem* item) const;

private:
    void buildTree(TreeItem* parent, const QString& path);
    QString formatSize(qint64 bytes) const;

    TreeItem* m_rootItem;
};