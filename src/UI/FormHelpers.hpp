#pragma once

#include <qboxlayout.h>

#include <QComboBox>
#include <QLabel>
#include <QPlainTextEdit>
#include <QString>
#include <QStringList>

#include "Editor/EditPopup/MultiSelectComboBox/MultiSelectComboBox.hpp"
#include "Keybindings/ArabicPlainTextEdit/ArabicPlainTextEdit.hpp"
#include "Theme/Theme.hpp"

inline ArabicPlainTextEdit* addArabicLabeledRow(QVBoxLayout* stack, const QString& label, const QString& value) {
  QHBoxLayout* row = new QHBoxLayout();

  QLabel* labelWidget = new QLabel(label);
  Theme::label(labelWidget);
  row->addWidget(labelWidget);

  ArabicPlainTextEdit* input = new ArabicPlainTextEdit(value);
  Theme::editor(input);
  row->addWidget(input);

  stack->addLayout(row);
  return input;
}

inline QPlainTextEdit* addLabeledRow(QVBoxLayout* stack, const QString& label, const QString& value) {
  QHBoxLayout* row = new QHBoxLayout();

  QLabel* labelWidget = new QLabel(label);
  Theme::label(labelWidget);
  row->addWidget(labelWidget);

  QPlainTextEdit* input = new QPlainTextEdit(value);
  Theme::editor(input);
  row->addWidget(input);

  stack->addLayout(row);
  return input;
}

inline QComboBox* addLabeledComboBox(QVBoxLayout* stack, const QString& label, const QStringList& items) {
  QHBoxLayout* row = new QHBoxLayout();

  QLabel* labelWidget = new QLabel(label);
  Theme::label(labelWidget);
  row->addWidget(labelWidget);

  QComboBox* input = new QComboBox();
  Theme::combo(input);
  input->addItems(items);
  row->addWidget(input);

  stack->addLayout(row);
  return input;
}

inline MultiSelectComboBox* addLabeledMultiSelect(QVBoxLayout* stack, const QString& label, const QStringList& items) {
  QHBoxLayout* row = new QHBoxLayout();

  QLabel* labelWidget = new QLabel(label);
  Theme::label(labelWidget);
  row->addWidget(labelWidget);

  MultiSelectComboBox* input = new MultiSelectComboBox();
  input->setItems(items);
  row->addWidget(input);

  stack->addLayout(row);
  return input;
}
