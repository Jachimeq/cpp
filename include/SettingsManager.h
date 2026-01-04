#pragma once

#include <QObject>
#include <QStringList>
#include "types.h"

class SettingsManager : public QObject
{
    Q_OBJECT

public:
    explicit SettingsManager(QObject* parent = nullptr);
    ~SettingsManager();

    void loadSettings();
    void saveSettings();

    const AppSettings& settings() const;
    void setSettings(const AppSettings& settings);

    const QList<FolderTemplate>& templates() const;
    void addTemplate(const FolderTemplate& template_);
    void removeTemplate(const QString& templateId);
    void updateTemplate(const FolderTemplate& template_);

signals:
    void settingsChanged();
    void templatesChanged();

private:
    void loadTemplates();
    void saveTemplates();
    void createDefaultTemplates();
    QString getTemplatesPath() const;
    QString getSettingsPath() const;

    AppSettings m_settings;
    QList<FolderTemplate> m_templates;
};