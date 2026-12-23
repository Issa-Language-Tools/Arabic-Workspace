#include "DictionaryPanel.hpp"

#include <QFrame>
#include <QHash>
#include <QJsonArray>
#include <QJsonObject>
#include <QLabel>
#include <QList>
#include <QPair>
#include <QScrollArea>
#include <QSettings>
#include <QStringList>
#include <QVBoxLayout>

#include "../../Plumbing/AppPaths.hpp"
#include "../Theme/Theme.hpp"

namespace {

constexpr int kFontSizeMin = 9;
constexpr int kFontSizeMax = 24;
constexpr int kFontSizeDefault = 13;

QWidget* makeCard(const QString& word, const QStringList& meanings, const QString& source, int baseFontSize) {
  QFrame* frame = new QFrame();
  Theme::cardFrame(frame);

  QVBoxLayout* layout = new QVBoxLayout(frame);
  layout->setContentsMargins(8, 6, 8, 6);
  layout->setSpacing(2);

  QLabel* wordLabel = new QLabel(word);
  Theme::cardWord(wordLabel, baseFontSize + 3);
  layout->addWidget(wordLabel);

  for (const QString& meaning : meanings) {
    QLabel* meaningLabel = new QLabel(meaning);
    meaningLabel->setWordWrap(true);
    Theme::cardMeaning(meaningLabel, baseFontSize);
    layout->addWidget(meaningLabel);
  }

  QLabel* sourceLabel = new QLabel(source);
  Theme::cardSource(sourceLabel, baseFontSize - 2);
  layout->addWidget(sourceLabel);

  return frame;
}

}  // namespace

DictionaryPanel::DictionaryPanel(QWidget* parent) : QWidget(parent) {
  QVBoxLayout* outer = new QVBoxLayout(this);
  outer->setContentsMargins(0, 0, 0, 0);

  QScrollArea* scroll = new QScrollArea();
  Theme::scrollArea(scroll);

  QWidget* container = new QWidget();
  Theme::transparent(container);

  m_cardsLayout = new QVBoxLayout(container);
  m_cardsLayout->setContentsMargins(8, 8, 8, 8);
  m_cardsLayout->setSpacing(8);

  scroll->setWidget(container);
  outer->addWidget(scroll);

  // Load the persisted card font size.
  QSettings settings(AppPaths::appDataDir() + "/config.ini", QSettings::IniFormat);
  m_fontSize = settings.value("dictionary/fontSize", kFontSizeDefault).toInt();
  m_fontSize = qBound(kFontSizeMin, m_fontSize, kFontSizeMax);

  render();  // initial empty state
}

void DictionaryPanel::setResults(const QJsonArray& results) {
  m_results = results;
  render();
}

void DictionaryPanel::increaseFont() {
  if (m_fontSize >= kFontSizeMax) return;
  ++m_fontSize;
  render();
  persistFontSize();
}

void DictionaryPanel::decreaseFont() {
  if (m_fontSize <= kFontSizeMin) return;
  --m_fontSize;
  render();
  persistFontSize();
}

void DictionaryPanel::render() {
  // Clear everything in the cards layout.
  while (m_cardsLayout->count() > 0) {
    QLayoutItem* item = m_cardsLayout->takeAt(0);
    if (QWidget* widget = item->widget()) {
      delete widget;
    }
    delete item;
  }

  struct GroupedWord {
    QStringList meanings;
    QString source;
  };

  QList<QPair<QString, GroupedWord>> groups;
  QHash<QPair<QString, QString>, int> groupIndex;

  for (const QJsonValue& resultValue : m_results) {
    const QJsonArray dictionaries =
      resultValue.toObject()["dictionaries"].toArray();

    for (const QJsonValue& dictValue : dictionaries) {
      const QJsonObject dict = dictValue.toObject();
      const QString source = dict["name"].toString();

      const QJsonArray roots = dict["roots"].toArray();
      for (const QJsonValue& rootValue : roots) {
        const QJsonArray words = rootValue.toObject()["words"].toArray();

        for (const QJsonValue& wordValue : words) {
          const QJsonObject word = wordValue.toObject();
          const QString text = word["word"].toString();
          const QString meaning = word["meaning"].toString();

          if (text.isEmpty() || meaning.isEmpty()) {
            continue;
          }

          const auto key = qMakePair(source, text);
          int idx = -1;
          const auto it = groupIndex.constFind(key);
          if (it != groupIndex.constEnd()) {
            idx = it.value();
          } else {
            idx = groups.size();
            groupIndex.insert(key, idx);
            groups.append({text, GroupedWord{}});
            groups[idx].second.source = source;
          }

          GroupedWord& group = groups[idx].second;
          if (!group.meanings.contains(meaning)) {
            group.meanings.append(meaning);
          }
        }
      }
    }
  }

  if (groups.isEmpty()) {
    QLabel* empty = new QLabel("No results");
    Theme::emptyState(empty);
    m_cardsLayout->addWidget(empty, 1);
    return;
  }

  for (const auto& entry : groups) {
    QWidget* card = makeCard(entry.first, entry.second.meanings, entry.second.source, m_fontSize);
    m_cardsLayout->addWidget(card);
  }
  m_cardsLayout->addStretch();
}

void DictionaryPanel::persistFontSize() {
  QSettings settings(AppPaths::appDataDir() + "/config.ini", QSettings::IniFormat);
  settings.setValue("dictionary/fontSize", m_fontSize);
}
