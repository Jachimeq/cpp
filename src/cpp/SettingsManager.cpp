#include "SettingsManager.h"
#include <QSettings>
#include <QDir>
#include <QStandardPaths>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include <QThread>
#include <QtGlobal>

SettingsManager::SettingsManager(QObject* parent)
    : QObject(parent)
{
    loadSettings();
}

SettingsManager::~SettingsManager()
{
    saveSettings();
}

void SettingsManager::loadSettings()
{
    QSettings settings;

    // General settings
    m_settings.maxScanDepth = settings.value("maxScanDepth", 10).toInt();
    m_settings.autoSave = settings.value("autoSave", true).toBool();
    m_settings.showHiddenFiles = settings.value("showHiddenFiles", false).toBool();
    m_settings.defaultView = settings.value("defaultView", "tree").toString();

    // Classification settings
    m_settings.enableAIClassification = settings.value("enableAIClassification", true).toBool();
    m_settings.classificationThreshold = settings.value("classificationThreshold", 0.5).toDouble();
    m_settings.customCategories = settings.value("customCategories").toStringList();

    // UI settings
    m_settings.theme = settings.value("theme", "system").toString();
    m_settings.language = settings.value("language", "en").toString();
    m_settings.fontSize = settings.value("fontSize", 10).toInt();

    // Audit settings
    m_settings.enableAuditOnLoad = settings.value("enableAuditOnLoad", false).toBool();
    m_settings.auditRules = settings.value("auditRules").toStringList();

    // Performance settings
    m_settings.threadCount = settings.value("threadCount", QThread::idealThreadCount()).toInt();
    m_settings.cacheSize = settings.value("cacheSize", 100).toInt();

    // Load templates
    loadTemplates();
}

void SettingsManager::saveSettings()
{
    QSettings settings;

    // General settings
    settings.setValue("maxScanDepth", m_settings.maxScanDepth);
    settings.setValue("autoSave", m_settings.autoSave);
    settings.setValue("showHiddenFiles", m_settings.showHiddenFiles);
    settings.setValue("defaultView", m_settings.defaultView);

    // Classification settings
    settings.setValue("enableAIClassification", m_settings.enableAIClassification);
    settings.setValue("classificationThreshold", m_settings.classificationThreshold);
    settings.setValue("customCategories", m_settings.customCategories);

    // UI settings
    settings.setValue("theme", m_settings.theme);
    settings.setValue("language", m_settings.language);
    settings.setValue("fontSize", m_settings.fontSize);

    // Audit settings
    settings.setValue("enableAuditOnLoad", m_settings.enableAuditOnLoad);
    settings.setValue("auditRules", m_settings.auditRules);

    // Performance settings
    settings.setValue("threadCount", m_settings.threadCount);
    settings.setValue("cacheSize", m_settings.cacheSize);

    // Save templates
    saveTemplates();
}

void SettingsManager::loadTemplates()
{
    QString templatesPath = getTemplatesPath();
    QDir templatesDir(templatesPath);

    if (!templatesDir.exists()) {
        createDefaultTemplates();
        return;
    }

    QStringList templateFiles = templatesDir.entryList({"*.json"}, QDir::Files);
    m_templates.clear();

    for (const QString& fileName : templateFiles) {
        QString filePath = templatesDir.absoluteFilePath(fileName);
        QFile file(filePath);

        if (file.open(QIODevice::ReadOnly)) {
            QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
            if (doc.isObject()) {
                FolderTemplate template_;
                QJsonObject obj = doc.object();

                template_.id = obj["id"].toString();
                template_.name = obj["name"].toString();
                template_.description = obj["description"].toString();

                QJsonArray structureArray = obj["structure"].toArray();
                for (const QJsonValue& value : structureArray) {
                    QJsonObject structureObj = value.toObject();
                    FolderStructureItem item;
                    item.name = structureObj["name"].toString();
                    item.type = structureObj["type"].toString();
                    item.description = structureObj["description"].toString();
                    template_.structure.append(item);
                }

                m_templates.append(template_);
            }
            file.close();
        }
    }

    if (m_templates.isEmpty()) {
        createDefaultTemplates();
    }
}

void SettingsManager::saveTemplates()
{
    QString templatesPath = getTemplatesPath();
    QDir templatesDir(templatesPath);

    if (!templatesDir.exists()) {
        templatesDir.mkpath(".");
    }

    for (int i = 0; i < m_templates.size(); ++i) {
        const FolderTemplate& template_ = m_templates.at(i);
        QJsonObject obj;
        obj["id"] = template_.id;
        obj["name"] = template_.name;
        obj["description"] = template_.description;

        QJsonArray structureArray;
        for (const FolderStructureItem& item : template_.structure) {
            QJsonObject itemObj;
            itemObj["name"] = item.name;
            itemObj["type"] = item.type;
            itemObj["description"] = item.description;
            structureArray.append(itemObj);
        }
        obj["structure"] = structureArray;

        QJsonDocument doc(obj);
        QString filePath = templatesDir.absoluteFilePath(template_.id + ".json");
        QFile file(filePath);

        if (file.open(QIODevice::WriteOnly)) {
            file.write(doc.toJson());
            file.close();
        }
    }
}

void SettingsManager::createDefaultTemplates()
{
    // Project template
    FolderTemplate projectTemplate;
    projectTemplate.id = "project";
    projectTemplate.name = "Software Project";
    projectTemplate.description = "Standard folder structure for software development projects";

    projectTemplate.structure = {
        {"src", "folder", "Source code files"},
        {"include", "folder", "Header files"},
        {"tests", "folder", "Unit and integration tests"},
        {"docs", "folder", "Documentation"},
        {"build", "folder", "Build artifacts"},
        {"scripts", "folder", "Build and utility scripts"},
        {"README.md", "file", "Project documentation"},
        {"LICENSE", "file", "License file"}
    };

    // Media library template
    FolderTemplate mediaTemplate;
    mediaTemplate.id = "media";
    mediaTemplate.name = "Media Library";
    mediaTemplate.description = "Organized structure for media files";

    mediaTemplate.structure = {
        {"Photos", "folder", "Image files"},
        {"Videos", "folder", "Video files"},
        {"Music", "folder", "Audio files"},
        {"Documents", "folder", "Related documents"},
        {"Archives", "folder", "Archived media"}
    };

    // Personal documents template
    FolderTemplate personalTemplate;
    personalTemplate.id = "personal";
    personalTemplate.name = "Personal Documents";
    personalTemplate.description = "Organized personal document storage";

    personalTemplate.structure = {
        {"Finance", "folder", "Financial documents"},
        {"Legal", "folder", "Legal documents"},
        {"Medical", "folder", "Medical records"},
        {"Education", "folder", "Educational documents"},
        {"Personal", "folder", "Personal correspondence"}
    };

    m_templates = {projectTemplate, mediaTemplate, personalTemplate};
    saveTemplates();
}

QString SettingsManager::getTemplatesPath() const
{
    QString appDataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return QDir(appDataPath).absoluteFilePath("templates");
}

QString SettingsManager::getSettingsPath() const
{
    QString appDataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return QDir(appDataPath).absoluteFilePath("settings.ini");
}

const AppSettings& SettingsManager::settings() const
{
    return m_settings;
}

void SettingsManager::setSettings(const AppSettings& settings)
{
    m_settings = settings;
    emit settingsChanged();
}

const QList<FolderTemplate>& SettingsManager::templates() const
{
    return m_templates;
}

void SettingsManager::addTemplate(const FolderTemplate& template_)
{
    m_templates.append(template_);
    saveTemplates();
    emit templatesChanged();
}

void SettingsManager::removeTemplate(const QString& templateId)
{
    m_templates.erase(std::remove_if(m_templates.begin(), m_templates.end(),
        [&templateId](const FolderTemplate& t) { return t.id == templateId; }), m_templates.end());
    saveTemplates();
    emit templatesChanged();
}

void SettingsManager::updateTemplate(const FolderTemplate& template_)
{
    for (FolderTemplate& t : m_templates) {
        if (t.id == template_.id) {
            t = template_;
            break;
        }
    }
    saveTemplates();
    emit templatesChanged();
}