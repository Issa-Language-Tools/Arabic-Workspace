#include "EditPopup.hpp"

#include <qnamespace.h>

#include <QApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QString>

#include "../../FormHelpers.hpp"
#include "../../Keybindings/Keybindings.hpp"
#include "../../Theme/Theme.hpp"
#include "../../Widgets/MultiSelectComboBox/MultiSelectComboBox.hpp"
#include "Word.hpp"

EditPopup::EditPopup(Word* word, const QStringList& wordforms, const QStringList& tags, QWidget* parent) : QDialog(parent) {
  setStyleSheet("background-color: rgb(40, 40, 40);");

  QVBoxLayout* stack = new QVBoxLayout(this);
  this->w = word;

  setKeybinds();

  QLabel* hint = new QLabel(m_keybinds->hintText());
  hint->setStyleSheet("color: #888; font-size: 12px;");
  hint->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
  hint->setWordWrap(true);

  m_inEnglish = addLabeledRow(stack, "[E]nglish", QString::fromStdString(w->english));
  m_inArabic = addLabeledRow(stack, "[A]rabic", QString::fromStdString(w->arabic));
  m_inSource = addLabeledRow(stack, "[S]ource", QString::fromStdString(w->source));
  m_inDialect = addLabeledRow(stack, "[D]ialect", QString::fromStdString(w->dialect));
  m_inWordForm = addLabeledMultiSelect(stack, "[W]ordform", wordforms);
  QStringList selected;
  const QStringList existing = QString::fromStdString(w->wordform).split(',', Qt::SkipEmptyParts);
  for (QString part : existing) {
    part = part.trimmed();
    if (!part.isEmpty()) {
      selected << part;
    }
  }
  m_inWordForm->setCheckedItems(selected);

  // Tags: multi-select from known tags, plus an inline "new tag" input.
  QHBoxLayout* tagsRow = new QHBoxLayout();
  QLabel* tagsLabel = new QLabel("Tags (Alt+Q)");
  Theme::label(tagsLabel);

  QStringList existingTags;
  const QStringList rawTags = QString::fromStdString(w->tags).split(',', Qt::SkipEmptyParts);
  for (QString part : rawTags) {
    part = part.trimmed();
    if (!part.isEmpty()) {
      existingTags << part;
    }
  }

  // Base the list on the configured tags, but keep any existing tags on the
  // word so editing never silently drops them.
  QStringList tagItems = tags;
  for (const QString& tag : existingTags) {
    if (!tagItems.contains(tag, Qt::CaseInsensitive)) {
      tagItems << tag;
    }
  }

  m_inTags = new MultiSelectComboBox();
  m_inTags->setItems(tagItems);
  m_inTags->setCheckedItems(existingTags);

  m_newTagInput = new QLineEdit();
  Theme::lineEdit(m_newTagInput, "New tag");

  QPushButton* addTagButton = new QPushButton("Add");
  Theme::button(addTagButton);
  connect(addTagButton, &QPushButton::clicked, this, [this]() {
    const QString tag = m_newTagInput->text().trimmed();
    if (!tag.isEmpty()) {
      m_inTags->addCheckedItem(tag);
      m_newTagInput->clear();
    }
  });

  tagsRow->addWidget(tagsLabel);
  tagsRow->addWidget(m_inTags, 1);
  tagsRow->addWidget(m_newTagInput, 1);
  tagsRow->addWidget(addTagButton);
  stack->addLayout(tagsRow);

  QPushButton* deleteButton = new QPushButton("Delete");
  Theme::button(deleteButton);

  QPushButton* saveButton = new QPushButton("Save");
  Theme::button(saveButton);
  QPushButton* cancelButton = new QPushButton("Cancel");
  Theme::button(cancelButton);

  QHBoxLayout* row = new QHBoxLayout();
  connect(deleteButton, &QPushButton::clicked, this, [this]() {
    const QString prompt = QString::fromStdString(w->arabic + " — " + w->english);
    if (QMessageBox::question(this, "Delete word", prompt,
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
      emit deleteRequested(w->id);
      reject();
    }
  });

  connect(saveButton, &QPushButton::clicked, this, [this]() { save(); });
  connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);

  row->addWidget(deleteButton);
  row->addStretch();
  row->addWidget(saveButton);
  row->addWidget(cancelButton);
  stack->addLayout(row);
  stack->addWidget(hint);
}

void EditPopup::save() {
  w->english = m_inEnglish->toPlainText().toStdString();
  w->arabic = m_inArabic->toPlainText().toStdString();
  w->source = m_inSource->toPlainText().toStdString();
  w->dialect = m_inDialect->toPlainText().toStdString();
  w->wordform = m_inWordForm->checkedItems().join(", ").toStdString();
  w->tags = m_inTags->checkedItems().join(", ").toStdString();
  accept();
}

void EditPopup::setKeybinds() {
  m_keybinds = new Keybindings(this, this);

  m_keybinds->bind("english", QKeySequence(Qt::ALT | Qt::Key_E), [this] { m_inEnglish->setFocus(); });
  m_keybinds->bind("arabic", QKeySequence(Qt::ALT | Qt::Key_A), [this] { m_inArabic->setFocus(); });
  m_keybinds->bind("source", QKeySequence(Qt::ALT | Qt::Key_S), [this] { m_inSource->setFocus(); });
  m_keybinds->bind("dialect", QKeySequence(Qt::ALT | Qt::Key_D), [this] { m_inDialect->setFocus(); });
  m_keybinds->bind("wordform", QKeySequence(Qt::ALT | Qt::Key_W), [this] { m_inWordForm->popup(); });
  m_keybinds->bind("tags", QKeySequence(Qt::ALT | Qt::Key_Q), [this] { m_inTags->popup(); });

  m_keybinds->bind("save", QKeySequence(Qt::CTRL | Qt::Key_S), [this] { save(); });
  m_keybinds->bind("save", QKeySequence(Qt::CTRL | Qt::Key_Return), [this] { save(); });
  m_keybinds->bind("save", QKeySequence(Qt::CTRL | Qt::Key_Enter), [this] { save(); });

  // swallow unbound Alt keys.
  m_keybinds->reserveModifier(Qt::AltModifier);
}
