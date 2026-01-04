#pragma once

#include <QObject>
#include <QFuture>
#include <QtConcurrent/QtConcurrent>
#include "types.h"

class FileSystemScanner : public QObject
{
    Q_OBJECT

public:
    explicit FileSystemScanner(QObject* parent = nullptr);
    ~FileSystemScanner();

    void scanDirectory(const QString& path);
    void stop();

signals:
    void started();
    void progress(int percentage, const QString& message);
    void finished(const TreeNode& rootNode);
    void error(const QString& errorMessage);

private:
    void scanDirectoryImpl(const QString& path);
    void scanDirectoryRecursive(TreeNode& node, int& processedItems, int totalItems);
    int countItems(const QString& path);

    QFuture<void> m_future;
    bool m_stopRequested;
};