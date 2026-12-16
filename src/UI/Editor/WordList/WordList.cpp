#include "WordList.hpp"

#include <QBoxLayout>
#include <QHeaderView>
#include <QPushButton>
#include <QSizePolicy>
#include <QTableWidget>
#include <QTableWidgetItem>

#include "../../Theme/Theme.hpp"
#include "../EditPopup/EditPopup.hpp"
#include "EntryDefaults.hpp"

namespace {
constexpr int kRowHeight = 40;
}  // namespace

WordList::WordList(const EntryDefaults* ed, QWidget* parent) : QWidget(parent), m_defaults(ed) {
  QVBoxLayout* stack = new QVBoxLayout(this);

  m_table = new QTableWidget(0, 4, this);
  m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
  m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
  m_table->setSelectionMode(QAbstractItemView::SingleSelection);
  Theme::table(m_table);
  m_table->setHorizontalHeaderLabels({"Arabic", "English", "Tags", ""});

  m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
  m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
  m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
  m_table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);
  m_table->setColumnWidth(3, 60);

  const int headerHeight = m_table->horizontalHeader()->sizeHint().height();
  m_table->setMinimumHeight(headerHeight + 3 * kRowHeight);
  m_table->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

  stack->addWidget(m_table);
}

void WordList::setWords(const std::vector<Word>& words) {
  m_words = words;

  m_table->setRowCount((int)m_words.size());
  for (int r = 0; r < (int)m_words.size(); ++r) {
    refreshRow(r);
  }
}

void WordList::editWord() {
  const int r = currentOrLastRow();
  Word* w = &m_words[r];

  EditPopup popup(w, m_defaults->wordforms, m_defaults->tags);

  bool deleteRequested = false;
  int deleteId = -1;

  connect(&popup, &EditPopup::deleteRequested, this, [&deleteRequested, &deleteId](int id) {
    deleteRequested = true;
    deleteId = id;
  });

  if (popup.exec() == QDialog::Accepted) {
    refreshRow(r);
    emit wordEdited(*w);
  } else if (deleteRequested) {
    emit wordDeleted(deleteId);
  }
}

void WordList::refreshRow(int r) {
  const Word& w = m_words[r];

  m_table->setItem(r, 0, new QTableWidgetItem(QString::fromStdString(w.arabic)));
  m_table->setItem(r, 1, new QTableWidgetItem(QString::fromStdString(w.english)));
  m_table->setItem(r, 2, new QTableWidgetItem(QString::fromStdString(w.tags)));

  QPushButton* editButton = new QPushButton("Edit");
  Theme::button(editButton);

  // Capture only the row index, then look up the Word when the button is clicked.
  connect(editButton, &QPushButton::clicked, this, [this, r]() { editWord(); });

  m_table->setCellWidget(r, 3, editButton);
  m_table->setRowHeight(r, kRowHeight);
}

int WordList::currentOrLastRow() const {
  const int row = m_table->currentRow();
  return row >= 0 ? row : m_table->rowCount() - 1;
}

void WordList::setCurrentRow(const int row) {
  const int rows = m_table->rowCount();
  if (rows == 0) return;

  const int clamped = std::max(0, std::min(row, rows - 1));
  m_table->setCurrentCell(clamped, 0);
  m_table->setFocus();
}

void WordList::moveSelection(int delta) {
  setCurrentRow(m_table->currentRow() + delta);
}

void WordList::selectRow(const int target) {
  setCurrentRow(target);
}

void WordList::selectFirstRow() {
  setCurrentRow(0);
}

void WordList::selectLastRow() {
  setCurrentRow(m_table->rowCount() - 1);
}
