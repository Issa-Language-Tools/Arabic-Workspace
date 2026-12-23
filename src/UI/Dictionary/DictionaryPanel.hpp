#pragma once

#include <QJsonArray>
#include <QWidget>

class QVBoxLayout;

class DictionaryPanel : public QWidget {
  Q_OBJECT
public:
  explicit DictionaryPanel(QWidget* parent = nullptr);

  void increaseFont();
  void decreaseFont();

public slots:
  void setResults(const QJsonArray& results);

private:
  void render();
  void persistFontSize();

  QVBoxLayout* m_cardsLayout;
  QJsonArray m_results;
  int m_fontSize = 13;
};
