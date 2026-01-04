#include "FolderClassifier.h"
#include <QThread>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QProcess>

FolderClassifier::FolderClassifier(QObject* parent)
    : QObject(parent)
    , m_stopRequested(false)
{
}

FolderClassifier::~FolderClassifier()
{
    stop();
}

void FolderClassifier::classifyFolders(const QList<TreeNode>& folders)
{
    if (m_future.isRunning()) {
        return; // Already classifying
    }

    m_stopRequested = false;
    m_future = QtConcurrent::run([this, folders]() {
        classifyFoldersImpl(folders);
    });
}

void FolderClassifier::stop()
{
    m_stopRequested = true;
    m_future.waitForFinished();
}

void FolderClassifier::classifyFoldersImpl(const QList<TreeNode>& folders)
{
    emit started();

    try {
        int totalFolders = folders.size();
        int processedFolders = 0;

        emit progress(0, "Starting classification...");

        QList<ClassificationResult> results;

        for (const TreeNode& folder : folders) {
            if (m_stopRequested) {
                emit error("Classification cancelled by user");
                return;
            }

            ClassificationResult result = classifySingleFolder(folder);
            results.append(result);

            processedFolders++;
            int percentage = (processedFolders * 100) / totalFolders;
            QString msg = QString("Classifying: ").append(folder.name);
            emit progress(percentage, msg);
        }

        if (m_stopRequested) {
            emit error("Classification cancelled by user");
            return;
        }

        emit progress(100, "Classification completed");
        emit finished(results);

    } catch (const std::exception& e) {
        emit error(QString("Classification failed: %1").arg(e.what()));
    }
}

ClassificationResult FolderClassifier::classifySingleFolder(const TreeNode& folder)
{
    ClassificationResult result;
    result.folderPath = folder.path;
    result.confidence = 0.0;

    // Call Rust AI classifier
    // For now, we'll simulate classification with basic heuristics
    // TODO: Integrate with actual Rust AI module

    QString folderName = folder.name.toLower();

    // Simple heuristic-based classification
    if (folderName.contains("doc") || folderName.contains("document")) {
        result.category = "Documents";
        result.confidence = 0.8;
        result.tags = {"documents", "files"};
    } else if (folderName.contains("pic") || folderName.contains("image") || folderName.contains("photo")) {
        result.category = "Images";
        result.confidence = 0.9;
        result.tags = {"images", "media"};
    } else if (folderName.contains("music") || folderName.contains("audio")) {
        result.category = "Music";
        result.confidence = 0.85;
        result.tags = {"music", "audio", "media"};
    } else if (folderName.contains("video") || folderName.contains("movie")) {
        result.category = "Videos";
        result.confidence = 0.85;
        result.tags = {"videos", "media"};
    } else if (folderName.contains("prog") || folderName.contains("code") || folderName.contains("src")) {
        result.category = "Development";
        result.confidence = 0.75;
        result.tags = {"code", "programming", "development"};
    } else if (folderName.contains("game")) {
        result.category = "Games";
        result.confidence = 0.8;
        result.tags = {"games", "entertainment"};
    } else if (folderName.contains("download")) {
        result.category = "Downloads";
        result.confidence = 0.7;
        result.tags = {"downloads", "temporary"};
    } else if (folderName.contains("backup") || folderName.contains("archive")) {
        result.category = "Archives";
        result.confidence = 0.75;
        result.tags = {"backup", "archive"};
    } else {
        result.category = "Miscellaneous";
        result.confidence = 0.5;
        result.tags = {"misc", "other"};
    }

    // Add size-based insights
    if (folder.size > 1024 * 1024 * 1024) { // > 1GB
        result.tags.append("large");
    } else if (folder.size < 1024 * 1024) { // < 1MB
        result.tags.append("small");
    }

    // Add file count insights
    int fileCount = countFilesInFolder(folder);
    if (fileCount > 100) {
        result.tags.append("high-volume");
    } else if (fileCount < 5) {
        result.tags.append("low-volume");
    }

    return result;
}

int FolderClassifier::countFilesInFolder(const TreeNode& folder)
{
    int count = 0;
    for (const TreeNode& child : folder.children) {
        if (child.isDirectory) {
            count += countFilesInFolder(child);
        } else {
            count++;
        }
    }
    return count;
}