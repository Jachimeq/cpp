#include "SearchWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QCheckBox>
#include <QGroupBox>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QStyle>

SearchWidget::SearchWidget(QWidget* parent)
    : QWidget(parent)
{
    setupUI();
    setupConnections();
}

SearchWidget::~SearchWidget()
{
}

void SearchWidget::setupUI()
{
    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(5);

    // Search input
    auto* searchGroup = new QGroupBox("Search");
    auto* searchLayout = new QVBoxLayout(searchGroup);

    m_searchEdit = new QLineEdit();
    m_searchEdit->setPlaceholderText("Search folders...");
    m_searchEdit->setClearButtonEnabled(true);
    searchLayout->addWidget(m_searchEdit);

    // Search options
    auto* optionsLayout = new QHBoxLayout();

    m_caseSensitiveCheck = new QCheckBox("Case sensitive");
    optionsLayout->addWidget(m_caseSensitiveCheck);

    m_regexCheck = new QCheckBox("Regex");
    optionsLayout->addWidget(m_regexCheck);

    optionsLayout->addStretch();
    searchLayout->addLayout(optionsLayout);

    layout->addWidget(searchGroup);

    // Filters
    auto* filterGroup = new QGroupBox("Filters");
    auto* filterLayout = new QVBoxLayout(filterGroup);

    // Size filters
    auto* sizeLayout = new QHBoxLayout();
    sizeLayout->addWidget(new QLabel("Size:"));
    m_minSizeCombo = new QComboBox();
    m_minSizeCombo->addItems({"Any", "1 KB", "10 KB", "100 KB", "1 MB", "10 MB", "100 MB", "1 GB"});
    sizeLayout->addWidget(m_minSizeCombo);

    sizeLayout->addWidget(new QLabel("to"));
    m_maxSizeCombo = new QComboBox();
    m_maxSizeCombo->addItems({"Any", "1 KB", "10 KB", "100 KB", "1 MB", "10 MB", "100 MB", "1 GB", "10 GB"});
    m_maxSizeCombo->setCurrentIndex(8); // Default to 10 GB
    sizeLayout->addWidget(m_maxSizeCombo);

    filterLayout->addLayout(sizeLayout);

    // Type filters
    auto* typeLayout = new QHBoxLayout();
    typeLayout->addWidget(new QLabel("Type:"));

    m_folderCheck = new QCheckBox("Folders");
    m_folderCheck->setChecked(true);
    typeLayout->addWidget(m_folderCheck);

    m_fileCheck = new QCheckBox("Files");
    typeLayout->addWidget(m_fileCheck);

    typeLayout->addStretch();
    filterLayout->addLayout(typeLayout);

    // Date filters
    auto* dateLayout = new QHBoxLayout();
    dateLayout->addWidget(new QLabel("Modified:"));

    m_modifiedWithinCombo = new QComboBox();
    m_modifiedWithinCombo->addItems({"Any time", "Today", "This week", "This month", "This year"});
    dateLayout->addWidget(m_modifiedWithinCombo);

    dateLayout->addStretch();
    filterLayout->addLayout(dateLayout);

    // Clear filters button
    auto* buttonLayout = new QHBoxLayout();
    m_clearFiltersButton = new QPushButton("Clear Filters");
    m_clearFiltersButton->setIcon(style()->standardIcon(QStyle::SP_LineEditClearButton));
    buttonLayout->addWidget(m_clearFiltersButton);
    buttonLayout->addStretch();

    filterLayout->addLayout(buttonLayout);

    layout->addWidget(filterGroup);

    // Results summary
    m_resultsLabel = new QLabel("No search active");
    m_resultsLabel->setStyleSheet("font-style: italic; color: #666;");
    layout->addWidget(m_resultsLabel);
}

void SearchWidget::setupConnections()
{
    connect(m_searchEdit, &QLineEdit::textChanged, this, &SearchWidget::onSearchTextChanged);
    connect(m_caseSensitiveCheck, &QCheckBox::toggled, this, &SearchWidget::onFiltersChanged);
    connect(m_regexCheck, &QCheckBox::toggled, this, &SearchWidget::onFiltersChanged);
    connect(m_minSizeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SearchWidget::onFiltersChanged);
    connect(m_maxSizeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SearchWidget::onFiltersChanged);
    connect(m_folderCheck, &QCheckBox::toggled, this, &SearchWidget::onFiltersChanged);
    connect(m_fileCheck, &QCheckBox::toggled, this, &SearchWidget::onFiltersChanged);
    connect(m_modifiedWithinCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SearchWidget::onFiltersChanged);
    connect(m_clearFiltersButton, &QPushButton::clicked, this, &SearchWidget::onClearFilters);
}

void SearchWidget::setResultsCount(int count)
{
    if (count == 0) {
        m_resultsLabel->setText("No matches found");
    } else if (count == 1) {
        m_resultsLabel->setText("1 match found");
    } else {
        m_resultsLabel->setText(QString("%1 matches found").arg(count));
    }
}

void SearchWidget::clearSearch()
{
    m_searchEdit->clear();
    clearFilters();
}

void SearchWidget::clearFilters()
{
    m_caseSensitiveCheck->setChecked(false);
    m_regexCheck->setChecked(false);
    m_minSizeCombo->setCurrentIndex(0);
    m_maxSizeCombo->setCurrentIndex(8); // 10 GB
    m_folderCheck->setChecked(true);
    m_fileCheck->setChecked(false);
    m_modifiedWithinCombo->setCurrentIndex(0);
}

SearchFilters SearchWidget::getFilters() const
{
    SearchFilters filters;

    filters.searchText = m_searchEdit->text();
    filters.caseSensitive = m_caseSensitiveCheck->isChecked();
    filters.useRegex = m_regexCheck->isChecked();

    // Size filters
    filters.minSize = sizeFromString(m_minSizeCombo->currentText());
    filters.maxSize = sizeFromString(m_maxSizeCombo->currentText());

    // Type filters
    filters.includeFolders = m_folderCheck->isChecked();
    filters.includeFiles = m_fileCheck->isChecked();

    // Date filters
    filters.modifiedWithinDays = daysFromString(m_modifiedWithinCombo->currentText());

    return filters;
}

qint64 SearchWidget::sizeFromString(const QString& sizeStr) const
{
    if (sizeStr == "Any") return 0;

    QStringList parts = sizeStr.split(" ");
    if (parts.size() != 2) return 0;

    double value = parts[0].toDouble();
    QString unit = parts[1];

    if (unit == "KB") return static_cast<qint64>(value * 1024);
    if (unit == "MB") return static_cast<qint64>(value * 1024 * 1024);
    if (unit == "GB") return static_cast<qint64>(value * 1024 * 1024 * 1024);

    return 0;
}

int SearchWidget::daysFromString(const QString& timeStr) const
{
    if (timeStr == "Any time") return -1;
    if (timeStr == "Today") return 1;
    if (timeStr == "This week") return 7;
    if (timeStr == "This month") return 30;
    if (timeStr == "This year") return 365;

    return -1;
}

void SearchWidget::onSearchTextChanged(const QString& text)
{
    emit searchChanged(text);
}

void SearchWidget::onFiltersChanged()
{
    emit filtersChanged();
}

void SearchWidget::onClearFilters()
{
    clearFilters();
    emit filtersChanged();
}