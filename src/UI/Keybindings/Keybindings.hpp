#pragma once

#include <QKeySequence>
#include <QObject>
#include <QPair>
#include <QString>
#include <QVector>
#include <functional>

class QEvent;
class QWidget;

class Keybindings : public QObject {
  Q_OBJECT

public:
  explicit Keybindings(QWidget* context, QObject* parent = nullptr);
  ~Keybindings() override;

  void bind(const QString& name, const QKeySequence& defaults, std::function<void()> action);

  // Reserves a modifier (e.g. Qt::AltModifier) for shortcuts. 
  // Any key press carrying swallowed before it reaches the focused widget.
  void reserveModifier(Qt::KeyboardModifiers mods);

  QString hintText() const;

protected:
  bool eventFilter(QObject* watched, QEvent* event) override;

private:
  QWidget* m_context;
  QVector<QPair<QString, QKeySequence>> m_bindings;
  Qt::KeyboardModifiers m_reservedModifiers = Qt::NoModifier;
  bool m_filterInstalled = false;
};
