#pragma once

#include <QDialog>
#include <QStringList>

class Keybindings;
class QPlainTextEdit;
class MultiSelectComboBox;
class Word;

class EditPopup : public QDialog {
  Q_OBJECT
public:
  explicit EditPopup(Word* word, const QStringList& wordforms, const QStringList& tags,
                     QWidget* parent = nullptr);

signals:
  void deleteRequested(int id);

private:
  void save();
  void setKeybinds();

private:
  QPlainTextEdit* m_inEnglish;
  QPlainTextEdit* m_inArabic;
  QPlainTextEdit* m_inSource;
  QPlainTextEdit* m_inDialect;
  MultiSelectComboBox* m_inWordForm;
  MultiSelectComboBox* m_inTags;
  Keybindings* m_keybinds;
  Word* w;
};
