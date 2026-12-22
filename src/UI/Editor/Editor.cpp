#include "Editor.hpp"

#include <qboxlayout.h>
#include <qkeysequence.h>
#include <qlabel.h>
#include <qnamespace.h>

#include <QSettings>
#include <QShortcut>
#include <QString>
#include <QStringList>

#include "../../Plumbing/AppPaths.hpp"
#include "../../Plumbing/Database/Database.hpp"
#include "../GatewayClient/GatewayClient.hpp"
#include "../Keybindings/Keybindings.hpp"
#include "EntryDefaults.hpp"
#include "NewEntry/NewEntry.hpp"
#include "WordList/WordList.hpp"

Editor::Editor(Database* db, EntryDefaults* ed, GatewayClient* gateway, QWidget* parent)
  : QWidget(parent), m_db(db), m_defaults(ed), m_gatewayClient(gateway) {
  QVBoxLayout* stack = new QVBoxLayout(this);

  m_wordList = new WordList(m_defaults);
  m_wordList->setWords(m_db->getUnexportedWords());
  m_newEntry = new NewEntry(m_defaults);

  // set editor wide keybinds
  setKeybinds();

  m_hint = new QLabel(m_keybinds->hintText());
  m_hint->setStyleSheet("color: #888; font-size: 12px;");
  m_hint->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
  m_hint->setWordWrap(true);

  // handlers
  connect(m_newEntry, &NewEntry::wordSaved, this, [this](const Word& w) {
    m_db->addNewWord(w);
    m_wordList->setWords(m_db->getUnexportedWords());
  });

  connect(m_newEntry, &NewEntry::searchRequested, this, [this](const QString& query) {
    m_wordList->setWords(m_db->searchWords(query.toStdString()));
    m_gatewayClient->lookup(query.toStdString());
  });

  connect(m_newEntry, &NewEntry::searchCleared, this, [this]() {
    m_wordList->setWords(m_db->getUnexportedWords());
  });

  connect(m_wordList, &WordList::wordEdited, this, [this](const Word& w) {
    m_db->updateWord(w);
    syncTagsFromWord(w);
  });

  connect(m_wordList, &WordList::wordDeleted, this, [this](int id) {
    m_db->deleteWord(id);
    refreshWords();
  });

  stack->addWidget(m_wordList, 1);
  stack->addWidget(m_newEntry);
  stack->addWidget(m_hint);
}

void Editor::focusEntry() {
  m_newEntry->focusArabic();
}

void Editor::addImportedWords(const std::vector<Word>& words) {
  for (const Word& w : words) {
    m_db->addNewWord(w);
  }
  m_wordList->setWords(m_db->getUnexportedWords());
}

void Editor::refreshWords() {
  m_wordList->setWords(m_db->getUnexportedWords());
}

void Editor::setKeybinds() {
  m_keybinds = new Keybindings(this, this);
  m_keybinds->bind("clear-search", QKeySequence(Qt::Key_Escape), [this] { m_newEntry->clearSearch(); });
  m_keybinds->bind("select-english", QKeySequence(Qt::ALT | Qt::Key_E), [this] { m_newEntry->focusEnglish(); });
  m_keybinds->bind("select-arabic", QKeySequence(Qt::ALT | Qt::Key_A), [this] { m_newEntry->focusArabic(); });
  m_keybinds->bind("save-word", QKeySequence(Qt::CTRL | Qt::Key_S), [this] { m_newEntry->save(); });
  m_keybinds->bind("edit-word", QKeySequence(Qt::CTRL | Qt::Key_E), [this] { m_wordList->editWord(); });
  m_keybinds->bind("row-up", QKeySequence(Qt::CTRL | Qt::Key_K), [this] { m_wordList->moveSelection(-1); });
  m_keybinds->bind("row-down", QKeySequence(Qt::CTRL | Qt::Key_J), [this] { m_wordList->moveSelection(1); });
  m_keybinds->bind("row-first", QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_K), [this] { m_wordList->selectFirstRow(); });
  m_keybinds->bind("row-last", QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_J), [this] { m_wordList->selectLastRow(); });

  // Alt is reserved for movement; swallow any Alt key that isn't bound above.
  m_keybinds->reserveModifier(Qt::AltModifier);
}

void Editor::syncTagsFromWord(const Word& w) {
  bool changed = false;

  const QStringList wordTags = QString::fromStdString(w.tags).split(',', Qt::SkipEmptyParts);
  for (QString tag : wordTags) {
    tag = tag.trimmed();
    if (tag.isEmpty()) continue;

    if (!m_defaults->tags.contains(tag, Qt::CaseInsensitive)) {
      m_defaults->tags << tag;
      changed = true;
    }
  }

  if (changed) {
    QSettings settings(AppPaths::appDataDir() + "/config.ini", QSettings::IniFormat);
    settings.setValue("defaults/tags", m_defaults->tags);
  }
}
