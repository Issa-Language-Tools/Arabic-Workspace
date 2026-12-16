#include "Keybindings.hpp"

#include <QApplication>
#include <QEvent>
#include <QKeyEvent>
#include <QShortcut>
#include <QWidget>
#include <utility>

namespace {
QString humanize(const QString& key) {
  QString s = key;
  s.replace('-', ' ');

  bool capitalizeNext = true;
  for (int i = 0; i < s.size(); ++i) {
    if (s[i].isSpace()) {
      capitalizeNext = true;
    } else if (capitalizeNext) {
      s[i] = s[i].toUpper();
      capitalizeNext = false;
    }
  }
  return s;
}
}  // namespace

Keybindings::Keybindings(QWidget* context, QObject* parent) : QObject(parent), m_context(context) {}

Keybindings::~Keybindings() {
  if (m_filterInstalled) {
    qApp->removeEventFilter(this);
  }
}

void Keybindings::bind(const QString& name, const QKeySequence& keys, std::function<void()> action) {
  QShortcut* sc = new QShortcut(keys, m_context);
  sc->setContext(Qt::WidgetWithChildrenShortcut);
  QObject::connect(sc, &QShortcut::activated, m_context, std::move(action));

  m_bindings.append({name, keys});
}

void Keybindings::reserveModifier(Qt::KeyboardModifiers mods) {
  m_reservedModifiers |= mods;

  if (!m_filterInstalled) {
    qApp->installEventFilter(this);
    m_filterInstalled = true;
  }
}

bool Keybindings::eventFilter(QObject* watched, QEvent* event) {
  if (event->type() != QEvent::KeyPress) {
    return QObject::eventFilter(watched, event);
  }

  QKeyEvent* ke = (QKeyEvent*)event;
  if (!(ke->modifiers() & m_reservedModifiers)) {
    return QObject::eventFilter(watched, event);
  }

  QWidget* focus = QApplication::focusWidget();
  if (!focus || (focus != m_context && !m_context->isAncestorOf(focus))) {
    return QObject::eventFilter(watched, event);
  }

  const QKeySequence pressed(ke->key() | (int)ke->modifiers());
  for (const auto& binding : m_bindings) {
    if (binding.second.matches(pressed) == QKeySequence::ExactMatch) {
      return QObject::eventFilter(watched, event);
    }
  }

  return true;
}

QString Keybindings::hintText() const {
  QStringList parts;
  for (const auto& [name, keys] : m_bindings) {
    parts << keys.toString(QKeySequence::NativeText) + ": " + humanize(name);
  }
  return parts.join(" • ");
}
