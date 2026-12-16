#pragma once

#include <QWidget>
#include <vector>

#include "Word.hpp"

class EntryDefaults;
class QTableWidget;

class WordList : public QWidget {
  Q_OBJECT
public:
  explicit WordList(const EntryDefaults* ed, QWidget* parent = nullptr);

  void setWords(const std::vector<Word>& words);
  void editWord();  // edit current selection or latest word if not selected
  
  void moveSelection(int delta);  // +1 down -1 up
  void selectRow(const int target); // select row directly
  void selectFirstRow();
  void selectLastRow();

  int currentOrLastRow() const;

signals:
  void wordEdited(const Word& w);
  void wordDeleted(int id);

private:
  void refreshRow(int r);
  void setCurrentRow(const int row);

private:
  QTableWidget* m_table;
  const EntryDefaults* m_defaults;
  std::vector<Word> m_words;
};
