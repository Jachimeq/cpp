#pragma once

#include <QObject>
#include <QFuture>
#include <QtConcurrent/QtConcurrent>
#include "types.h"

class AuditEngine : public QObject
{
    Q_OBJECT

public:
    explicit AuditEngine(QObject* parent = nullptr);
    ~AuditEngine();

    void auditFolders(TreeNode* rootNode);
    void stop();

    void setRootPath(const QString& path) { m_rootPath = path; }

signals:
    void started();
    void progress(int percentage, const QString& message);
    void finished(const QList<AuditFinding>& findings);
    void error(const QString& errorMessage);

private:
    void auditFoldersImpl(TreeNode* rootNode);
    void auditEmptyFolders(const TreeNode& node, QList<AuditFinding>& findings);
    void auditNamingConvention(const TreeNode& node, QList<AuditFinding>& findings);
    void auditLargeFolders(const TreeNode& node, QList<AuditFinding>& findings);
    void auditDuplicateNames(const TreeNode& node, QList<AuditFinding>& findings);
    void auditOrganizationPatterns(const TreeNode& node, QList<AuditFinding>& findings);

    QFuture<void> m_future;
    bool m_stopRequested;
    QString m_rootPath;
};