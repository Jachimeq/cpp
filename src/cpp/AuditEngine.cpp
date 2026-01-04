#include "AuditEngine.h"
#include <QDir>
#include <QFileInfo>
#include <QRegularExpression>
#include <QThread>
#include <QDebug>

AuditEngine::AuditEngine(QObject* parent)
    : QObject(parent)
    , m_stopRequested(false)
{
}

AuditEngine::~AuditEngine()
{
    stop();
}

void AuditEngine::auditFolders(TreeNode* rootNode)
{
    if (m_future.isRunning()) {
        return; // Already auditing
    }

    m_stopRequested = false;
    m_future = QtConcurrent::run([this, rootNode]() {
        auditFoldersImpl(rootNode);
    });
}

void AuditEngine::stop()
{
    m_stopRequested = true;
    m_future.waitForFinished();
}

void AuditEngine::auditFoldersImpl(TreeNode* rootNode)
{
    emit started();

    try {
        QList<AuditFinding> findings;

        emit progress(0, "Analyzing folder structure...");

        m_rootPath = rootNode->path;

        // Perform various audit checks
        auditEmptyFolders(*rootNode, findings);
        auditNamingConvention(*rootNode, findings);
        auditLargeFolders(*rootNode, findings);
        auditDuplicateNames(*rootNode, findings);
        auditOrganizationPatterns(*rootNode, findings);

        if (m_stopRequested) {
            emit error("Audit cancelled by user");
            return;
        }

        emit progress(100, "Audit completed");
        emit finished(findings);

    } catch (const std::exception& e) {
        emit error(QString("Audit failed: %1").arg(e.what()));
    }
}

void AuditEngine::auditEmptyFolders(const TreeNode& node, QList<AuditFinding>& findings)
{
    // Use iterative approach to avoid stack overflow on deep trees
    QList<const TreeNode*> stack;
    stack.append(&node);

    while (!stack.isEmpty() && !m_stopRequested) {
        const TreeNode* current = stack.takeLast();

        // Check if folder is empty (no subfolders and no files)
        bool hasChildren = !current->children.isEmpty();

        if (!hasChildren && current->isDirectory) {
            AuditFinding finding;
            finding.type = AuditFindingType::EmptyFolder;
            finding.path = current->path;
            finding.message = "Empty folder found";
            findings.append(finding);
        }

        // Add subfolders to stack
        for (const TreeNode& child : current->children) {
            if (child.isDirectory) {
                stack.append(&child);
            }
        }
    }
}

void AuditEngine::auditNamingConvention(const TreeNode& node, QList<AuditFinding>& findings)
{
    // Use iterative approach to avoid stack overflow on deep trees
    QList<const TreeNode*> stack;
    stack.append(&node);

    while (!stack.isEmpty() && !m_stopRequested) {
        const TreeNode* current = stack.takeLast();

        // Check for problematic naming patterns
        QString name = current->name;

        // Check for spaces at beginning/end
        if (name.startsWith(" ") || name.endsWith(" ")) {
            AuditFinding finding;
            finding.type = AuditFindingType::NamingIssue;
            finding.path = current->path;
            finding.message = "Folder name has leading/trailing spaces";
            findings.append(finding);
        }

        // Check for special characters
        QRegularExpression specialChars("[<>:\"|?*]");
        if (specialChars.match(name).hasMatch()) {
            AuditFinding finding;
            finding.type = AuditFindingType::NamingIssue;
            finding.path = current->path;
            finding.message = "Folder name contains special characters";
            finding.description = QString("Folder name '%1' contains special characters that may cause issues.").arg(name);
            finding.suggestion = "Avoid using special characters in folder names.";
            findings.append(finding);
        }

        // Check for very long names
        if (name.length() > 100) {
            AuditFinding finding;
            finding.type = AuditFindingType::NamingIssue;
            finding.path = current->path;
            finding.message = "Folder name is very long";
            findings.append(finding);
        }

        // Add subfolders to stack
        for (const TreeNode& child : current->children) {
            if (child.isDirectory) {
                stack.append(&child);
            }
        }
    }
}

void AuditEngine::auditLargeFolders(const TreeNode& node, QList<AuditFinding>& findings)
{
    // Use iterative approach to avoid stack overflow on deep trees
    QList<const TreeNode*> stack;
    stack.append(&node);

    while (!stack.isEmpty() && !m_stopRequested) {
        const TreeNode* current = stack.takeLast();

        // Check for folders with many files/subfolders
        int childCount = current->children.size();
        if (childCount > 100) {
            AuditFinding finding;
            finding.type = AuditFindingType::LargeFolder;
            finding.path = current->path;
            finding.message = QString("Large folder with %1 items").arg(childCount);
            findings.append(finding);
        }

        // Check for folders with large total size
        qint64 sizeGB = current->size / (1024 * 1024 * 1024);
        if (sizeGB > 10) { // More than 10GB
            AuditFinding finding;
            finding.type = AuditFindingType::LargeFolder;
            finding.path = current->path;
            finding.message = QString("Very large folder (%1 GB)").arg(sizeGB);
            findings.append(finding);
        }

        // Add subfolders to stack
        for (const TreeNode& child : current->children) {
            if (child.isDirectory) {
                stack.append(&child);
            }
        }
    }
}

void AuditEngine::auditDuplicateNames(const TreeNode& node, QList<AuditFinding>& findings)
{
    // Use iterative approach to avoid stack overflow on deep trees
    QList<const TreeNode*> stack;
    stack.append(&node);

    while (!stack.isEmpty() && !m_stopRequested) {
        const TreeNode* current = stack.takeLast();

        QHash<QString, QList<QString>> nameMap;

        // Build map of names to paths
        for (const TreeNode& child : current->children) {
            QString lowerName = child.name.toLower();
            nameMap[lowerName].append(child.path);
        }

        // Find duplicates
        for (auto it = nameMap.begin(); it != nameMap.end(); ++it) {
            if (it.value().size() > 1) {
                AuditFinding finding;
                finding.type = AuditFindingType::DuplicateNames;
                finding.path = current->path;
                finding.message = QString("Duplicate folder names: '%1'").arg(it.key());
                findings.append(finding);
            }
        }

        // Add subfolders to stack
        for (const TreeNode& child : current->children) {
            if (child.isDirectory) {
                stack.append(&child);
            }
        }
    }
}

void AuditEngine::auditOrganizationPatterns(const TreeNode& node, QList<AuditFinding>& findings)
{
    // Use iterative approach to avoid stack overflow on deep trees
    QList<const TreeNode*> stack;
    stack.append(&node);

    while (!stack.isEmpty() && !m_stopRequested) {
        const TreeNode* current = stack.takeLast();

        // Check for common organization issues
        QStringList childNames;
        for (const TreeNode& child : current->children) {
            if (child.isDirectory) {
                childNames.append(child.name.toLower());
            }
        }

        // Check for mixed file types in root
        if (current->path == m_rootPath) {
            bool hasDocuments = childNames.contains(QRegularExpression("doc|document|paper|report"));
            bool hasImages = childNames.contains(QRegularExpression("pic|image|photo|picture"));
            bool hasMusic = childNames.contains(QRegularExpression("music|audio|song"));
            bool hasVideos = childNames.contains(QRegularExpression("video|movie|film"));

            int mediaTypes = (hasDocuments ? 1 : 0) + (hasImages ? 1 : 0) + (hasMusic ? 1 : 0) + (hasVideos ? 1 : 0);

            if (mediaTypes > 2) {
                AuditFinding finding;
                finding.type = AuditFindingType::OrganizationIssue;
                finding.severity = AuditSeverity::Info;
                finding.path = current->path;
                finding.message = "Mixed content types in root folder";
                finding.description = "Root folder contains folders for different types of content.";
                finding.suggestion = "Consider organizing content into categorized subfolders (Documents, Media, etc.).";
                findings.append(finding);
            }
        }

        // Add subfolders to stack
        for (const TreeNode& child : current->children) {
            if (child.isDirectory) {
                stack.append(&child);
            }
        }
    }
}