#pragma once

#include <QString>
#include <QStringList>
#include <QDateTime>
#include <QVariant>
#include <QJsonObject>
#include <QJsonArray>
#include <memory>
#include <vector>
#include <unordered_map>

// Forward declarations
class TreeNode;
class AuditFinding;
class TemplateDefinition;

// Tree node
struct TreeNode {
    QString name;
    QString path;
    qint64 size;
    bool isDirectory;
    QDateTime lastModified;
    QList<TreeNode> children;
};

// Tree node representing a folder
struct TreeNodeData {
    QString name;
    QString path;
    QStringList tags;
    QDateTime modifiedDate;
    qint64 size = 0;
    bool isDirectory = true;
    QStringList children; // IDs of child nodes
    bool expanded = false;
    bool selected = false;
    bool favorite = false;

    QJsonObject toJson() const;
    static TreeNodeData fromJson(const QJsonObject& obj);
};

// Audit finding severity levels
enum class AuditSeverity {
    Info,
    Low,
    Medium,
    High
};

// Audit finding types
enum class AuditFindingType {
    EmptyFolder,
    NamingIssue,
    LargeFolder,
    DuplicateNames,
    OrganizationIssue
};

// Audit finding result
struct AuditFinding {
    AuditFindingType type;
    QString path;
    QString message;
    QString description;
    QString suggestion;
    AuditSeverity severity;
};

// Structure template definition
struct TemplateDefinition {
    QString id;
    QString name;
    QString description;
    QStringList folders;
    std::unordered_map<QString, QStringList> tags;

    QJsonObject toJson() const;
    static TemplateDefinition fromJson(const QJsonObject& obj);
};

// Folder structure item
struct FolderStructureItem {
    QString name;
    QString type;
    QString description;
};

// Folder template
struct FolderTemplate {
    QString id;
    QString name;
    QString description;
    QList<FolderStructureItem> structure;
};

// Classification result
struct ClassificationResult {
    QString folderPath;
    QString category;
    QStringList tags;
    double confidence = 0.0;
    QString reasoning;

    QJsonObject toJson() const;
    static ClassificationResult fromJson(const QJsonObject& obj);
};

// Search filter options
struct SearchFilters {
    QString searchText;
    bool caseSensitive;
    qint64 minSize;
    qint64 maxSize;
    bool includeFolders;
    bool includeFiles;
    int modifiedWithinDays;
    bool useRegex;
};

// Application settings
struct AppSettings {
    int maxScanDepth;
    QString defaultView;
    bool enableAIClassification;
    double classificationThreshold;
    QStringList customCategories;
    QString theme;
    QString language;
    bool enableAuditOnLoad;
    QStringList auditRules;
    int threadCount;
    qint64 cacheSize;
    QString primaryColor = "#667eea";
    QString secondaryColor = "#764ba2";
    QString aiModel = "mistral";
    int batchSize = 5;
    bool autoSave = true;
    bool compactMode = false;
    int fontSize = 10;
    int maxDepth = 10;
    bool showHiddenFiles = false;

    QJsonObject toJson() const;
    static AppSettings fromJson(const QJsonObject& obj);
};

// Operation history entry
struct HistoryEntry {
    QString id;
    QDateTime timestamp;
    QString action;
    QString description;
    QString nodeId;
    QVariant details;

    QJsonObject toJson() const;
    static HistoryEntry fromJson(const QJsonObject& obj);
};

// Progress callback type
using ProgressCallback = std::function<void(int, const QString&)>;

// Classification callback type
using ClassificationCallback = std::function<void(const QString&, const ClassificationResult&)>;