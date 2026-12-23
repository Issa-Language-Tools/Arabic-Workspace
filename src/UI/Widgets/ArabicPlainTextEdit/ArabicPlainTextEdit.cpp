#include "ArabicPlainTextEdit.hpp"

#include <QHash>
#include <QKeyEvent>

namespace {
// Standard Arabic 101 keyboard layout, mapped from the physical QWERTY keys.
const QHash<QChar, QChar>& arabicMap() {
  static const QHash<QChar, QChar> map = {
    {'q', QChar(0x0636)},   // ض
    {'w', QChar(0x0635)},   // ص
    {'e', QChar(0x062B)},   // ث
    {'r', QChar(0x0642)},   // ق
    {'t', QChar(0x0641)},   // ف
    {'y', QChar(0x063A)},   // غ
    {'u', QChar(0x0639)},   // ع
    {'i', QChar(0x0647)},   // ه
    {'o', QChar(0x062E)},   // خ
    {'p', QChar(0x062D)},   // ح
    {'[', QChar(0x062C)},   // ج
    {']', QChar(0x062F)},   // د
    {'a', QChar(0x0634)},   // ش
    {'s', QChar(0x0633)},   // س
    {'d', QChar(0x064A)},   // ي
    {'f', QChar(0x0628)},   // ب
    {'g', QChar(0x0644)},   // ل
    {'h', QChar(0x0627)},   // ا
    {'j', QChar(0x062A)},   // ت
    {'k', QChar(0x0646)},   // ن
    {'l', QChar(0x0645)},   // م
    {';', QChar(0x0643)},   // ك
    {'\'', QChar(0x0637)},  // ط
    {'z', QChar(0x0626)},   // ئ
    {'x', QChar(0x0621)},   // ء
    {'c', QChar(0x0624)},   // ؤ
    {'v', QChar(0x0631)},   // ر
    {'n', QChar(0x0649)},   // ى
    {'m', QChar(0x0629)},   // ة
    {',', QChar(0x0648)},   // و
    {'.', QChar(0x0632)},   // ز
    {'/', QChar(0x0638)},   // ظ
  };
  return map;
}

// Harakaat (Arabic diacritics) live on the shifted keys of the Arabic 101 layout.
const QHash<QChar, QChar>& harakaMap() {
  static const QHash<QChar, QChar> map = {
    {'Q', QChar(0x064E)},   // َ fatha
    {'W', QChar(0x064B)},   // ً fathatan
    {'E', QChar(0x064F)},   // ُ damma
    {'R', QChar(0x064C)},   // ٌ dammatan
    {'A', QChar(0x0650)},   // ِ kasra
    {'S', QChar(0x064D)},   // ٍ kasratan
    {'~', QChar(0x0651)},   // ّ shadda
    {'Z', QChar(0x0651)},   // ّ shadda
    {'X', QChar(0x0652)},   // ْ sukoon
  };
  return map;
}
}  // namespace

void ArabicPlainTextEdit::keyPressEvent(QKeyEvent* event) {
  const QString text = event->text();

  const bool hasShortcutMod =
    event->modifiers() & (Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier);

  // Already-Arabic input passes through unchanged.
  const bool isArabic =
    !text.isEmpty() && text.at(0).unicode() >= 0x0600 && text.at(0).unicode() <= 0x06FF;

  // Shortcuts, non-printable keys and Arabic text all go through the normal path.
  if (hasShortcutMod || text.isEmpty() || isArabic) {
    QPlainTextEdit::keyPressEvent(event);
    return;
  }

  const QChar c = text.at(0);

  // Harakaat are checked before lowercasing: they are bound to the shifted keys.
  const QHash<QChar, QChar>& haraka = harakaMap();
  if (haraka.contains(c)) {
    insertPlainText(QString(haraka.value(c)));
    event->accept();
    return;
  }

  const QChar lower = c.toLower();

  // 'b' is special: the Arabic layout maps it to lam-alef (two characters).
  if (lower == QLatin1Char('b')) {
    insertPlainText(QString(QChar(0x0644)) + QChar(0x0627));  // لا
    event->accept();
    return;
  }

  const QHash<QChar, QChar>& map = arabicMap();
  if (map.contains(lower)) {
    insertPlainText(QString(map.value(lower)));  // inserts at the caret position
    event->accept();                             // swallow the Latin character
    return;
  }

  QPlainTextEdit::keyPressEvent(event);
}
