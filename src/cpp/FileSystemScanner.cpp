#include "FileSystemScanner.h"
#include <QDir>
#include <QDirIterator>
#include <QThread>
#include <QDebug>

FileSystemScanner::FileSystemScanner(QObject* parent)
    : QObject(parent)
    , m_stopRequested(false)
{
}

FileSystemScanner::~FileSystemScanner()
{
    stop();
}

void FileSystemScanner::scanDirectory(const QString& path)
{
    if (m_future.isRunning()) {
        return; // Already scanning
    }

    m_stopRequested = false;
    m_future = QtConcurrent::run([this, path]() {
        scanDirectoryImpl(path);
    });
}

void FileSystemScanner::stop()
{
    m_stopRequested = true;
    m_future.waitForFinished();
}

void FileSystemScanner::scanDirectoryImpl(const QString& path)
{
    emit started();

    try {
        QDir rootDir(path);
        if (!rootDir.exists()) {
            emit error("Directory does not exist: " + path);
            return;
        }

        // Count total items for progress calculation
        int totalItems = countItems(path);
        int processedItems = 0;

        emit progress(0, "Scanning directory structure...");

        // Build the tree structure
        TreeNode rootNode;
        rootNode.path = path;
        rootNode.name = QFileInfo(path).fileName();
        rootNode.isDirectory = true;
        rootNode.size = 0;

        scanDirectoryRecursive(rootNode, processedItems, totalItems);

        if (m_stopRequested) {
            emit error("Scan cancelled by user");
            return;
        }

        emit progress(100, "Scan completed");
        emit finished(rootNode);

    } catch (const std::exception& e) {
        emit error(QString("Scan failed: %1").arg(e.what()));
    }
}

void FileSystemScanner::scanDirectoryRecursive(TreeNode& node, int& processedItems, int totalItems)
{
    if (m_stopRequested) {
        return;
    }

    QDir dir(node.path);
    QFileInfoList entries = dir.entryInfoList(QDir::Dirs | QDir::Files | QDir::NoDotAndDotDot, QDir::Name);

    for (const QFileInfo& entry : entries) {
        if (m_stopRequested) {
            return;
        }

        TreeNode childNode;
        childNode.path = entry.absoluteFilePath();
        childNode.name = entry.fileName();
        childNode.isDirectory = entry.isDir();
        childNode.lastModified = entry.lastModified();

        if (entry.isDir()) {
            childNode.size = 0;
            // Recursively scan subdirectory
            scanDirectoryRecursive(childNode, processedItems, totalItems);
        } else {
            childNode.size = entry.size();
        }

        node.children.append(childNode);
        node.size += childNode.size;

        processedItems++;
        int percentage = (processedItems * 100) / totalItems;
        QString msg = QString("Scanning: ").append(childNode.name);
        emit progress(percentage, msg);
    }
}

int FileSystemScanner::countItems(const QString& path)
{
    int count = 0;
    QDirIterator it(path, QDir::Dirs | QDir::Files | QDir::NoDotAndDotDot, QDirIterator::Subdirectories);

    while (it.hasNext()) {
        it.next();
        count++;
    }

    return count;
}