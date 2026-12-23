#include "Theme.hpp"

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QFileDialog>
#include <QFrame>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPalette>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QTabWidget>
#include <QTableWidget>
#include <QWidget>

namespace Theme {

void applyDarkPalette(QApplication& app) {
  QPalette p;
  const QColor window(40, 40, 40);
  const QColor base(50, 50, 50);
  const QColor button(55, 55, 55);
  const QColor text(245, 245, 245);
  const QColor muted(150, 150, 150);
  const QColor highlight(90, 90, 90);

  p.setColor(QPalette::Window, window);
  p.setColor(QPalette::WindowText, text);
  p.setColor(QPalette::Base, base);
  p.setColor(QPalette::AlternateBase, QColor(45, 45, 45));
  p.setColor(QPalette::Text, text);
  p.setColor(QPalette::Button, button);
  p.setColor(QPalette::ButtonText, text);
  p.setColor(QPalette::Highlight, highlight);
  p.setColor(QPalette::HighlightedText, text);
  p.setColor(QPalette::Light, QColor(70, 70, 70));
  p.setColor(QPalette::Midlight, QColor(60, 60, 60));
  p.setColor(QPalette::Mid, QColor(45, 45, 45));
  p.setColor(QPalette::Dark, QColor(30, 30, 30));
  p.setColor(QPalette::Shadow, QColor(20, 20, 20));
  p.setColor(QPalette::ToolTipBase, base);
  p.setColor(QPalette::ToolTipText, text);
  p.setColor(QPalette::PlaceholderText, muted);

  p.setColor(QPalette::Disabled, QPalette::WindowText, muted);
  p.setColor(QPalette::Disabled, QPalette::Text, muted);
  p.setColor(QPalette::Disabled, QPalette::ButtonText, muted);

  app.setPalette(p);
}

void editor(QPlainTextEdit* e, QString placeholder) {
  e->setStyleSheet(
    "background-color: rgb(50, 50, 50);"
    "color: rgb(245, 245, 245);"
    "font-size: 20px;"
    "border: 1px solid rgb(200, 200, 200);");
  e->setFixedHeight(55);
  e->setPlaceholderText(placeholder);
  e->setTabChangesFocus(true);
}

void lineEdit(QLineEdit* e, QString placeholder) {
  e->setStyleSheet(
    "background-color: rgb(50, 50, 50);"
    "color: rgb(245, 245, 245);"
    "font-size: 20px;"
    "border: 1px solid rgb(200, 200, 200);");
  e->setFixedHeight(55);
  e->setPlaceholderText(placeholder);
}

void searchBox(QLineEdit* e, QString placeholder) {
  e->setStyleSheet(
    "background-color: rgb(50, 50, 50);"
    "color: rgb(245, 245, 245);"
    "font-size: 16px;"
    "border: 1px solid rgb(200, 200, 200);");
  e->setFixedHeight(32);
  e->setPlaceholderText(placeholder);
}

void label(QLabel* l) {
  l->setStyleSheet(
    "color: rgb(245, 245, 245);"
    "font-weight: bold;"
    "font-size: 20px;");
}

void cardFrame(QFrame* f) {
  f->setStyleSheet(
    "QFrame { background-color: rgb(50, 50, 50); border-radius: 6px; }");
}

void cardWord(QLabel* l, int fontSize) {
  l->setStyleSheet(
    QString("color: rgb(245, 245, 245); font-size: %1px; font-weight: bold;")
      .arg(fontSize));
}

void cardMeaning(QLabel* l, int fontSize) {
  l->setStyleSheet(
    QString("color: rgb(220, 220, 220); font-size: %1px;").arg(fontSize));
}

void cardSource(QLabel* l, int fontSize) {
  l->setStyleSheet(
    QString("color: rgb(150, 150, 150); font-size: %1px;").arg(fontSize));
}

void emptyState(QLabel* l) {
  l->setAlignment(Qt::AlignCenter);
  l->setWordWrap(true);
  l->setStyleSheet(
    "background-color: rgb(60, 60, 60);"
    "color: rgb(160, 160, 160);"
    "font-size: 14px;"
    "border-radius: 6px;"
    "padding: 12px;");
}

void scrollArea(QScrollArea* area) {
  area->setWidgetResizable(true);
  area->setStyleSheet("QScrollArea { border: none; background: transparent; }");
}

void transparent(QWidget* w) {
  w->setStyleSheet("background: transparent;");
}

void button(QPushButton* b) {
  b->setStyleSheet(
    "background-color: rgb(55, 55, 55);"
    "color: rgb(245, 245, 245);"
    "font-size: 20px;"
    "font-weight: bold;");
  b->setMaximumWidth(80);
}

void combo(QComboBox* c) {
  c->setStyleSheet(
    "QComboBox {"
    "  background-color: rgb(50, 50, 50);"
    "  color: rgb(245, 245, 245);"
    "  font-size: 20px;"
    "  border: 1px solid rgb(200, 200, 200);"
    "}"
    "QComboBox QAbstractItemView {"
    "  background-color: rgb(50, 50, 50);"
    "  color: rgb(245, 245, 245);"
    "  selection-background-color: rgb(70, 70, 70);"
    "  border: 1px solid rgb(200, 200, 200);"
    "}");
  c->setFixedHeight(55);
}

void checkbox(QCheckBox* b) {
  b->setStyleSheet(
    "QCheckBox {"
    "  color: rgb(245, 245, 245);"
    "  font-size: 20px;"
    "}");
}

void fileDialog(QFileDialog* d) {
  d->setStyleSheet(
    "QFileDialog { background-color: rgb(40, 40, 40); }"
    "QLabel { color: rgb(245, 245, 245); font-size: 20px; }"
    "QLineEdit {"
    "  background-color: rgb(50, 50, 50);"
    "  color: rgb(245, 245, 245);"
    "  font-size: 20px;"
    "  border: 1px solid rgb(200, 200, 200);"
    "}"
    "QPushButton {"
    "  background-color: rgb(55, 55, 55);"
    "  color: rgb(245, 245, 245);"
    "  font-size: 20px;"
    "  font-weight: bold;"
    "}"
    "QToolButton {"
    "  background-color: rgb(55, 55, 55);"
    "  color: rgb(245, 245, 245);"
    "}"
    "QListView, QTreeView, QTableView {"
    "  background-color: rgb(50, 50, 50);"
    "  color: rgb(245, 245, 245);"
    "  font-size: 20px;"
    "}"
    "QHeaderView::section {"
    "  background-color: rgb(55, 55, 55);"
    "  color: rgb(245, 245, 245);"
    "  border: none;"
    "}"
    "QComboBox {"
    "  background-color: rgb(50, 50, 50);"
    "  color: rgb(245, 245, 245);"
    "}");
}

void comboButton(QPushButton* b) {
  b->setStyleSheet(
    "QPushButton {"
    "  background-color: rgb(50, 50, 50);"
    "  color: rgb(245, 245, 245);"
    "  font-size: 20px;"
    "  border: 1px solid rgb(200, 200, 200);"
    "  text-align: left;"
    "  padding-left: 8px;"
    "}"
    "QPushButton:hover {"
    "  background-color: rgb(60, 60, 60);"
    "}");
  b->setFixedHeight(55);
}

void checkList(QListWidget* l) {
  l->setStyleSheet(
    "QListWidget {"
    "  background-color: rgb(50, 50, 50);"
    "  color: rgb(245, 245, 245);"
    "  font-size: 20px;"
    "  border: 1px solid rgb(200, 200, 200);"
    "}"
    "QListWidget::item {"
    "  padding: 4px;"
    "}"
    "QListWidget::item:hover {"
    "  background-color: rgb(70, 70, 70);"
    "}"
    "QListWidget::item:selected {"
    "  background-color: rgb(90, 90, 90);"
    "  color: rgb(245, 245, 245);"
    "}");
}

void table(QTableWidget* t) {
  t->setStyleSheet(
    "QTableWidget {"
    "  background-color: rgb(40, 40, 40);"
    "  color: rgb(245, 245, 245);"
    "  gridline-color: rgb(55, 55, 55);"
    "  border: none;"
    "}"
    "QTableWidget::item {"
    "  padding: 4px;"
    "}"
    "QHeaderView::section {"
    "  background-color: rgb(55, 55, 55);"
    "  color: rgb(245, 245, 245);"
    "  font-weight: bold;"
    "  padding: 4px;"
    "  border: none;"
    "}"
    "QTableWidget QTableCornerButton::section {"
    "  background-color: rgb(55, 55, 55);"
    "  border: none;"
    "}");
}

void tabs(QTabWidget* t) {
  t->setStyleSheet(
    "QTabWidget::pane {"
    "  border: none;"
    "  background-color: rgb(40, 40, 40);"
    "}"
    "QTabBar::tab {"
    "  background-color: rgb(55, 55, 55);"
    "  color: rgb(245, 245, 245);"
    "  padding: 6px 12px;"
    "  border: none;"
    "  border-radius: 6px;"
    "}"
    "QTabBar::tab:selected {"
    "  background-color: rgb(40, 40, 40);"
    "}"
    "QTabBar::tab:hover:!selected {"
    "  background-color: rgb(70, 70, 70);"
    "}");
}

void rail(QWidget* w) {
  w->setStyleSheet("background-color: rgb(70, 70, 70);");
}

void railButton(QPushButton* b) {
  b->setFixedSize(44, 44);
  b->setStyleSheet(
    "QPushButton {"
    "  background-color: transparent;"
    "  color: rgb(190, 190, 190);"
    "  border: none;"
    "  font-size: 18px;"
    "}"
    "QPushButton:hover { background-color: rgb(80, 80, 80); }"
    "QPushButton:checked {"
    "  background-color: rgb(90, 90, 90);"
    "  border-left: 2px solid rgb(120, 180, 255);"
    "  color: rgb(245, 245, 245);"
    "}");
}

void topBar(QWidget* w) {
  w->setStyleSheet("background-color: rgb(55, 55, 55);");
}

}  // namespace Theme
