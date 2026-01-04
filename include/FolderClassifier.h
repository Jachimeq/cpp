#pragma once

#include <QObject>
#include <QFuture>
#include <QtConcurrent/QtConcurrent>
#include "types.h"

class FolderClassifier : public QObject
{
    Q_OBJECT

public:
    explicit FolderClassifier(QObject* parent = nullptr);
    ~FolderClassifier();

    void classifyFolders(const QList<TreeNode>& folders);
    void stop();

signals:
    void started();
    void progress(int percentage, const QString& message);
    void finished(const QList<ClassificationResult>& results);
    void error(const QString& errorMessage);

private:
    void classifyFoldersImpl(const QList<TreeNode>& folders);
    ClassificationResult classifySingleFolder(const TreeNode& folder);
    int countFilesInFolder(const TreeNode& folder);

    QFuture<void> m_future;
    bool m_stopRequested;
};