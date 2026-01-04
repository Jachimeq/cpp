#pragma once

#include <QWidget>
#include <QList>
#include "types.h"

class QPushButton;
class QLabel;
class QComboBox;
class QProgressBar;
class QGroupBox;

class ControlPanel : public QWidget
{
    Q_OBJECT

public:
    explicit ControlPanel(QWidget* parent = nullptr);
    ~ControlPanel();

    void setCurrentPath(const QString& path);
    void setTemplates(const QList<FolderTemplate>& templates);
    void setProgress(int percentage, const QString& message);
    void setClassificationStatus(const QString& status);
    void setAuditStatus(const QString& status);

signals:
    void loadFolderRequested();
    void classifyRequested();
    void classifyAllRequested();
    void auditRequested();
    void templateApplied(const QString& templateId);
    void templatePreviewed(const QString& templateId);

private slots:
    void onLoadClicked();
    void onClassifySelectedClicked();
    void onClassifyAllClicked();
    void onAuditClicked();
    void onApplyTemplateClicked();
    void onPreviewTemplateClicked();
    void onTemplateChanged(int index);

private:
    void setupUI();
    void setupConnections();
    void enableControls(bool enabled);

    QString m_currentPath;
    QList<FolderTemplate> m_templates;

    // UI elements
    QPushButton* m_loadButton;
    QLabel* m_currentPathLabel;

    QPushButton* m_classifySelectedButton;
    QPushButton* m_classifyAllButton;
    QLabel* m_classificationStatus;

    QPushButton* m_auditButton;
    QLabel* m_auditStatus;

    QComboBox* m_templateCombo;
    QPushButton* m_applyTemplateButton;
    QPushButton* m_previewTemplateButton;

    QProgressBar* m_progressBar;
    QLabel* m_progressLabel;
};