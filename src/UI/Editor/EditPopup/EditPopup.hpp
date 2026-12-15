#pragma once

#include <QDialog>
#include <QStringList>

class QLineEdit;
class QPlainTextEdit;
class MultiSelectComboBox;
class Word;

class EditPopup : public QDialog {
  Q_OBJECT
public:
  explicit EditPopup(Word* word, const QStringList& wordforms, const QStringList& tags,
                     QWidget* parent = nullptr);
  ~EditPopup();

protected:
  bool eventFilter(QObject* watched, QEvent* event) override;

signals:
  void deleteRequested(int id);

private:
  void save();

private:
  QPlainTextEdit* m_inEnglish;
  QPlainTextEdit* m_inArabic;
  QPlainTextEdit* m_inSource;
  QPlainTextEdit* m_inDialect;
  MultiSelectComboBox* m_inWordForm;
  MultiSelectComboBox* m_inTags;
  QLineEdit* m_newTagInput;
  Word* w;
};
