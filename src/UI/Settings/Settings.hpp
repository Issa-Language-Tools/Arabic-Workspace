#pragma once

#include <qtmetamacros.h>
#include <QWidget>

class QPlainTextEdit;
class QLabel;
class QShowEvent;
class EntryDefaults;
class Keybindings;

class Settings : public QWidget {
  Q_OBJECT
public:
  explicit Settings(EntryDefaults* ed, QWidget* parent = nullptr);

protected:
  void showEvent(QShowEvent* event) override;

private:
  void save();
  void setKeybinds();

private:
  QPlainTextEdit* m_inSource;
  QPlainTextEdit* m_inDialect;
  QPlainTextEdit* m_inWordform;
  QPlainTextEdit* m_inTags;
  EntryDefaults* m_defaults;
  Keybindings* m_keybinds;
  QLabel* m_hint;

signals:
  void defaultsChanged();
};
