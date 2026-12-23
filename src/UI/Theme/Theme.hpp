#pragma once

#include <QString>
class QApplication;
class QCheckBox;
class QComboBox;
class QFileDialog;
class QFrame;
class QLabel;
class QLineEdit;
class QListWidget;
class QPlainTextEdit;
class QPushButton;
class QScrollArea;
class QTableWidget;
class QTabWidget;
class QWidget;

namespace Theme {
void applyDarkPalette(QApplication& app);
void editor(QPlainTextEdit* e, QString placeholder = "");
void lineEdit(QLineEdit* e, QString placeholder = "");
void searchBox(QLineEdit* e, QString placeholder = "");
void label(QLabel* l);
void cardFrame(QFrame* f);
void cardWord(QLabel* l, int fontSize);
void cardMeaning(QLabel* l, int fontSize);
void cardSource(QLabel* l, int fontSize);
void emptyState(QLabel* l);
void button(QPushButton* b);
void combo(QComboBox* c);
void comboButton(QPushButton* b);
void checkbox(QCheckBox* b);
void fileDialog(QFileDialog* d);
void checkList(QListWidget* l);
void scrollArea(QScrollArea* area);
void transparent(QWidget* w);
void table(QTableWidget* t);
void tabs(QTabWidget* t);
void rail(QWidget* w);
void railButton(QPushButton* b);
void topBar(QWidget* w);
}  // namespace Theme
