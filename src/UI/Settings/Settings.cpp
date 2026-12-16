#include "Settings.hpp"

#include <QPushButton>
#include <QSettings>
#include <QShowEvent>
#include <QVBoxLayout>

#include "../../Plumbing/AppPaths.hpp"
#include "../FormHelpers.hpp"
#include "../Keybindings/Keybindings.hpp"
#include "../Theme/Theme.hpp"
#include "EntryDefaults.hpp"

Settings::Settings(EntryDefaults* ed, QWidget* parent) : QWidget(parent), m_defaults(ed) {
  QVBoxLayout* stack = new QVBoxLayout(this);

  m_inSource = addLabeledRow(stack, "[S]ource", m_defaults->source);
  m_inDialect = addLabeledRow(stack, "[D]ialect", m_defaults->dialect);
  m_inWordform = addLabeledRow(stack, "[W]ordforms (comma separated)", m_defaults->wordforms.join(", "));
  m_inTags = addLabeledRow(stack, "Tags (comma separated) (Alt+Q)", m_defaults->tags.join(", "));

  QPushButton* saveButton = new QPushButton("Save");
  Theme::button(saveButton);

  setKeybinds();
  m_hint = new QLabel(m_keybinds->hintText());
  m_hint->setStyleSheet("color: #888; font-size: 12px;");
  m_hint->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
  m_hint->setWordWrap(true);

  connect(saveButton, &QPushButton::clicked, this, &Settings::save);

  stack->addWidget(saveButton);
  stack->addWidget(m_hint);
  stack->addStretch();
}

void Settings::showEvent(QShowEvent* event) {
  QWidget::showEvent(event);

  // Re-sync in case defaults changed elsewhere (e.g. tags added from the
  // edit popup).
  m_inSource->setPlainText(m_defaults->source);
  m_inDialect->setPlainText(m_defaults->dialect);
  m_inWordform->setPlainText(m_defaults->wordforms.join(", "));
  m_inTags->setPlainText(m_defaults->tags.join(", "));
}

void Settings::save() {

  const auto splitList = [](const QString& text) {
    QStringList out;
    const QStringList raw = text.split(',', Qt::SkipEmptyParts);
    for (QString part : raw) {
      part = part.trimmed();
      if (!part.isEmpty()) out.append(part);
    }
    return out;
  };

  m_defaults->dialect = m_inDialect->toPlainText().trimmed();
  m_defaults->wordforms = splitList(m_inWordform->toPlainText());
  m_defaults->tags = splitList(m_inTags->toPlainText());
  m_defaults->source = m_inSource->toPlainText().trimmed();

  QSettings settings(AppPaths::appDataDir() + "/config.ini", QSettings::IniFormat);
  settings.setValue("defaults/source", m_defaults->source);
  settings.setValue("defaults/dialect", m_defaults->dialect);
  settings.setValue("defaults/wordforms", m_defaults->wordforms);
  settings.setValue("defaults/tags", m_defaults->tags);
  emit defaultsChanged();
}

void Settings::setKeybinds() {
  m_keybinds = new Keybindings(this, this);
  m_keybinds->bind("save-setting", QKeySequence(Qt::CTRL | Qt::Key_S), [this] { save(); });
  m_keybinds->bind("source", QKeySequence(Qt::ALT | Qt::Key_S), [this] { m_inSource->setFocus(); });
  m_keybinds->bind("dialect", QKeySequence(Qt::ALT | Qt::Key_D), [this] { m_inDialect->setFocus(); });
  m_keybinds->bind("wordforms", QKeySequence(Qt::ALT | Qt::Key_W), [this] { m_inWordform->setFocus(); });
  m_keybinds->bind("tags", QKeySequence(Qt::ALT | Qt::Key_Q), [this] { m_inTags->setFocus(); });

  // Alt is reserved for field focus; swallow unbound Alt keys.
  m_keybinds->reserveModifier(Qt::AltModifier);
}


