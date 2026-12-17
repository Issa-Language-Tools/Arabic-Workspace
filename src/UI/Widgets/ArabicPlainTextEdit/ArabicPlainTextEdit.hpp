#pragma once

#include <QPlainTextEdit>

class ArabicPlainTextEdit : public QPlainTextEdit {
  Q_OBJECT
public:
  using QPlainTextEdit::QPlainTextEdit;

protected:
  void keyPressEvent(QKeyEvent* event) override;
};
