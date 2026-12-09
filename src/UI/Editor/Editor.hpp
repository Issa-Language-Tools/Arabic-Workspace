#pragma once

#include <QWidget>
#include <vector>

#include "Word.hpp"

class Keybindings;
class GatewayClient;
class Database;
class EntryDefaults;
class NewEntry;
class WordList;
class QLabel;

class Editor : public QWidget {
public:
  explicit Editor(Database* db, EntryDefaults* ed, GatewayClient* gateway, QWidget* parent = nullptr);
  void addImportedWords(const std::vector<Word>& words);
  void refreshWords();
  void focusEntry();

private:
  void syncTagsFromWord(const Word& w);
  void setKeybinds();

private:
  Database* m_db;
  NewEntry* m_newEntry;
  WordList* m_wordList;
  Keybindings* m_keybinds;
  QLabel* m_hint;
  EntryDefaults* m_defaults;
  GatewayClient* m_gatewayClient;
};
