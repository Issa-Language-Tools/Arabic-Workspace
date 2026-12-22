#include "DictionaryPanel.hpp"

#include <QFrame>
#include <QHash>
#include <QJsonArray>
#include <QJsonObject>
#include <QLabel>
#include <QList>
#include <QPair>
#include <QScrollArea>
#include <QStringList>
#include <QVBoxLayout>

#include "../Theme/Theme.hpp"

namespace {

QWidget* makeCard(const QString& word, const QStringList& meanings, const QString& source) {
  QFrame* frame = new QFrame();
  Theme::cardFrame(frame);

  QVBoxLayout* layout = new QVBoxLayout(frame);
  layout->setContentsMargins(8, 6, 8, 6);
  layout->setSpacing(2);

  QLabel* wordLabel = new QLabel(word);
  Theme::cardWord(wordLabel);
  layout->addWidget(wordLabel);

  for (const QString& meaning : meanings) {
    QLabel* meaningLabel = new QLabel(meaning);
    meaningLabel->setWordWrap(true);
    Theme::cardMeaning(meaningLabel);
    layout->addWidget(meaningLabel);
  }

  QLabel* sourceLabel = new QLabel(source);
  Theme::cardSource(sourceLabel);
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
  m_cardsLayout->addStretch();

  scroll->setWidget(container);
  outer->addWidget(scroll);
}

void DictionaryPanel::setResults(const QJsonArray& results) {
  // Clear existing cards, leaving only the trailing stretch item.
  while (m_cardsLayout->count() > 1) {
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

  for (const QJsonValue& resultValue : results) {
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

  for (const auto& entry : groups) {
    QWidget* card = makeCard(entry.first, entry.second.meanings, entry.second.source);
    m_cardsLayout->insertWidget(m_cardsLayout->count() - 1, card);
  }
}
