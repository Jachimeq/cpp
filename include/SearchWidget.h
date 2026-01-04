#pragma once

#include <QWidget>
#include "types.h"

class QLineEdit;
class QCheckBox;
class QComboBox;
class QPushButton;
class QLabel;

class SearchWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SearchWidget(QWidget* parent = nullptr);
    ~SearchWidget();

    void setResultsCount(int count);
    void clearSearch();
    void clearFilters();
    SearchFilters getFilters() const;

signals:
    void searchChanged(const QString& text);
    void filtersChanged();

private slots:
    void onSearchTextChanged(const QString& text);
    void onFiltersChanged();
    void onClearFilters();

private:
    void setupUI();
    void setupConnections();
    qint64 sizeFromString(const QString& sizeStr) const;
    int daysFromString(const QString& timeStr) const;

    QLineEdit* m_searchEdit;
    QCheckBox* m_caseSensitiveCheck;
    QCheckBox* m_regexCheck;
    QComboBox* m_minSizeCombo;
    QComboBox* m_maxSizeCombo;
    QCheckBox* m_folderCheck;
    QCheckBox* m_fileCheck;
    QComboBox* m_modifiedWithinCombo;
    QPushButton* m_clearFiltersButton;
    QLabel* m_resultsLabel;
};