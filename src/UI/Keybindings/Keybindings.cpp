#include "Keybindings.hpp"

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

void Keybindings::bind(const QString& name, const QKeySequence& keys, std::function<void()> action) {
  QShortcut* sc = new QShortcut(keys, m_context);
  sc->setContext(Qt::WidgetWithChildrenShortcut);
  QObject::connect(sc, &QShortcut::activated, m_context, std::move(action));

  m_bindings.append({name, keys});
}

QString Keybindings::hintText() const {
  QStringList parts;
  for (const auto& [name, keys] : m_bindings) {
    parts << keys.toString(QKeySequence::NativeText) + ": " + humanize(name);
  }
  return parts.join(" • ");
}
