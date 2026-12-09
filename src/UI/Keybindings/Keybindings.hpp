#pragma once

#include <QKeySequence>
#include <QObject>
#include <QString>
#include <functional>

class QWidget;

class Keybindings : public QObject {
  Q_OBJECT

public:
  explicit Keybindings(QWidget* context, QObject* parent = nullptr);

  void bind(const QString& name, const QKeySequence& defaults, std::function<void()> action);
  QString hintText() const;

private:
  QWidget* m_context;
  QVector<QPair<QString, QKeySequence>> m_bindings;
};
