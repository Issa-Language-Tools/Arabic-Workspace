#include <qboxlayout.h>
#include <qlogging.h>
#include <qnamespace.h>
#include <qpushbutton.h>

#include <QAction>
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QFont>
#include <QMainWindow>
#include <QMenu>
#include <QMenuBar>
#include <QProcess>
#include <QSettings>
#include <QShortcut>
#include <QSplitter>
#include <QWidget>

#include <DockAreaWidget.h>
#include <DockManager.h>
#include <DockWidget.h>

#include "../structs/EntryDefaults.hpp"
#include "./Plumbing/AppPaths.hpp"
#include "./Plumbing/Database/Database.hpp"
#include "UI/Dictionary/DictionaryPanel.hpp"
#include "UI/Widgets/MultiSelectComboBox/MultiSelectComboBox.hpp"
#include "UI/Editor/Editor.hpp"
#include "UI/Editor/ImportExport/ExportHelper/ExportHelper.hpp"
#include "UI/Editor/ImportExport/ImportHelper/ImportHelper.hpp"
#include "UI/GatewayClient/GatewayClient.hpp"
#include "UI/Settings/Settings.hpp"
#include "UI/Theme/Theme.hpp"
#include "UI/TitleBar/TitleBar.hpp"

EntryDefaults loadDefaults();

namespace {
QString findServicesDir() {
  QDir dir(QCoreApplication::applicationDirPath());

  for (int i = 0; i < 4; ++i) {
    if (QFile::exists(dir.filePath("services/server.ts"))) {
      return dir.absoluteFilePath("services");
    }
    if (!dir.cdUp()) break;
  }

  if (QFile::exists("services/server.ts")) {
    return "services";
  }

  return QString();
}
}  // namespace

int main(int argc, char* argv[]) {
  QApplication app(argc, argv);
  QCoreApplication::setOrganizationName("Issa-Language-Tools");
  QCoreApplication::setApplicationName("Language-Workspace");
  app.setFont(QFont("Noto Sans", 14));
  Theme::applyDarkPalette(app);

  QProcess* nodeService = new QProcess();
  const QString servicesDir = findServicesDir();

  if (servicesDir.isEmpty()) {
    qWarning() << "could not locate services directory";
  } else {
    nodeService->setWorkingDirectory(servicesDir);
    nodeService->start("node", QStringList{"server.ts"});

    if (!nodeService->waitForStarted(3000)) {
      qWarning() << "failed to start node service: " << nodeService->errorString();
    }
  }

  QObject::connect(nodeService, &QProcess::readyReadStandardOutput, nodeService, [nodeService]() {
    qInfo() << nodeService->readAllStandardOutput();
  });

  QObject::connect(nodeService, &QProcess::readyReadStandardError, nodeService, [nodeService]() {
    qWarning() << nodeService->readAllStandardError();
  });

  // Run Migrations:
  Database db;

  EntryDefaults entryDefault = loadDefaults();

  QMainWindow window;
  window.resize(1280, 720);

  // Dockable workspace (Qt Advanced Docking System).
  // Hide the "list all tabs" and "detach group" title-bar buttons.
  ads::CDockManager::setConfigFlag(ads::CDockManager::DockAreaHasTabsMenuButton, false);
  ads::CDockManager::setConfigFlag(ads::CDockManager::DockAreaHasUndockButton, false);

  ads::CDockManager* dockMgr = new ads::CDockManager();

  GatewayClient* gateway = new GatewayClient(&window);
  Editor* editor = new Editor(&db, &entryDefault, gateway);
  DictionaryPanel* dictionaryPanel = new DictionaryPanel();
  dictionaryPanel->setMinimumWidth(240);
  Settings* settings = new Settings(&entryDefault);

  QObject::connect(gateway, &GatewayClient::resultsReady,
                   dictionaryPanel, &DictionaryPanel::setResults);

  ads::CDockWidget* editorDock = new ads::CDockWidget(dockMgr, "Words");
  editorDock->setWidget(editor);
  ads::CDockAreaWidget* editorArea = dockMgr->addDockWidget(ads::CenterDockWidgetArea, editorDock);

  ads::CDockWidget* dictDock = new ads::CDockWidget(dockMgr, "Dictionary");
  dictDock->setWidget(dictionaryPanel);
  dockMgr->addDockWidget(ads::LeftDockWidgetArea, dictDock);

  ads::CDockWidget* settingsDock = new ads::CDockWidget(dockMgr, "Settings");
  settingsDock->setWidget(settings);
  dockMgr->addDockWidgetTabToArea(settingsDock, editorArea);
  settingsDock->toggleView(false);

  QWidget* sidebar = new QWidget();
  Theme::rail(sidebar);
  QVBoxLayout* sidebarLayout = new QVBoxLayout(sidebar);
  sidebarLayout->setContentsMargins(0, 0, 0, 0);
  sidebarLayout->setSpacing(0);

  QHBoxLayout* navRow = new QHBoxLayout();
  navRow->setContentsMargins(4, 4, 4, 4);
  navRow->setSpacing(4);

  auto addRailButton = [](const QString& glyph, const QString& tooltip, ads::CDockWidget* dock) {
    QPushButton* btn = new QPushButton(glyph);
    Theme::railButton(btn);
    btn->setCheckable(true);
    btn->setToolTip(tooltip);
    btn->setCursor(Qt::PointingHandCursor);
    QObject::connect(btn, &QPushButton::clicked, dock, [dock, btn]() {
      dock->toggleView(true);
      if (ads::CDockAreaWidget* area = dock->dockAreaWidget()) {
        area->setCurrentDockWidget(dock);
      }
      btn->setChecked(true);
    });
    QObject::connect(dock, &ads::CDockWidget::visibilityChanged, btn, [btn](bool visible) {
      btn->setChecked(visible);
    });
    return btn;
  };

  QPushButton* editorRailBtn = addRailButton("📝", "Editor", editorDock);
  QPushButton* dictRailBtn = addRailButton("📖", "Dictionary", dictDock);
  QPushButton* settingsRailBtn = addRailButton("⚙", "Settings", settingsDock);
  navRow->addWidget(editorRailBtn);
  navRow->addWidget(dictRailBtn);
  navRow->addWidget(settingsRailBtn);
  navRow->addStretch();

  sidebarLayout->addLayout(navRow);
  sidebarLayout->addStretch();

  editorRailBtn->setChecked(true);
  dictRailBtn->setChecked(true);

  // Global shortcuts: Ctrl+1..3 focus the matching rail panel.
  auto bindRailShortcut = [&window](const QKeySequence& keys, QPushButton* btn) {
    QShortcut* sc = new QShortcut(keys, &window);
    sc->setContext(Qt::ApplicationShortcut);
    QObject::connect(sc, &QShortcut::activated, btn, [btn]() { btn->click(); });
  };
  bindRailShortcut(QKeySequence(Qt::CTRL | Qt::Key_1), editorRailBtn);
  bindRailShortcut(QKeySequence(Qt::CTRL | Qt::Key_2), dictRailBtn);
  bindRailShortcut(QKeySequence(Qt::CTRL | Qt::Key_3), settingsRailBtn);

  // Ctrl+` toggles the sidebar (fullscreen view of the dock area).
  QShortcut* toggleSidebarSc = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_QuoteLeft), &window);
  toggleSidebarSc->setContext(Qt::ApplicationShortcut);
  QObject::connect(toggleSidebarSc, &QShortcut::activated, &window, [sidebar]() {
    sidebar->setVisible(!sidebar->isVisible());
  });

  // Ctrl+= / Ctrl+- adjust the dictionary card font size.
  QShortcut* incFontSc = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_Equal), &window);
  incFontSc->setContext(Qt::ApplicationShortcut);
  QObject::connect(incFontSc, &QShortcut::activated, dictionaryPanel, [dictionaryPanel]() {
    dictionaryPanel->increaseFont();
  });

  QShortcut* decFontSc = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_Minus), &window);
  decFontSc->setContext(Qt::ApplicationShortcut);
  QObject::connect(decFontSc, &QShortcut::activated, dictionaryPanel, [dictionaryPanel]() {
    dictionaryPanel->decreaseFont();
  });

  // Title row: app title + menu bar on one line (no dead space).
  QWidget* topBar = new QWidget();
  Theme::topBar(topBar);
  QHBoxLayout* topBarLayout = new QHBoxLayout(topBar);
  topBarLayout->setContentsMargins(0, 0, 0, 0);
  topBarLayout->setSpacing(0);

  QMenuBar* menuBar = new QMenuBar();
  QMenu* fileMenu = menuBar->addMenu("&File");
  QAction* importAction = fileMenu->addAction("Import…");
  QAction* exportAction = fileMenu->addAction("Export…");

  topBarLayout->addWidget(menuBar);
  topBarLayout->addWidget(new TitleBar("Language Workspace"), 1);

  QObject::connect(importAction, &QAction::triggered, &window, [&window, editor, &entryDefault]() {
    ImportHelper popup(&entryDefault, &window);
    QObject::connect(&popup, &ImportHelper::imported, editor,
                     [editor](const std::vector<Word>& words) { editor->addImportedWords(words); });
    popup.exec();
  });
  QObject::connect(exportAction, &QAction::triggered, &window, [&window, editor, &db]() {
    ExportHelper popup(&db, &window);
    QObject::connect(&popup, &ExportHelper::exported, editor,
                     [editor](int count) { editor->refreshWords(); });
    popup.exec();
  });

  QObject::connect(settings, &Settings::defaultsChanged, &window, [editorArea, editorDock]() {
    editorArea->setCurrentDockWidget(editorDock);
  });

  QWidget* central = new QWidget();
  QVBoxLayout* centralLayout = new QVBoxLayout(central);
  centralLayout->setContentsMargins(0, 0, 0, 0);
  centralLayout->setSpacing(0);
  centralLayout->addWidget(topBar);

  QSplitter* body = new QSplitter(Qt::Horizontal);
  body->setHandleWidth(2);
  body->addWidget(sidebar);
  body->addWidget(dockMgr);
  body->setStretchFactor(1, 1);
  body->setSizes({160, 1120});

  centralLayout->addWidget(body, 1);
  window.setCentralWidget(central);

  // Restore the persisted layout (dock arrangement + sidebar).
  QSettings layoutSettings(AppPaths::appDataDir() + "/layout.ini", QSettings::IniFormat);
  const QByteArray dockState = layoutSettings.value("dock/state").toByteArray();
  if (!dockState.isEmpty()) {
    dockMgr->restoreState(dockState);
  }
  const QByteArray splitterState = layoutSettings.value("sidebar/state").toByteArray();
  if (!splitterState.isEmpty()) {
    body->restoreState(splitterState);
  }
  sidebar->setVisible(layoutSettings.value("sidebar/visible", true).toBool());

  // Sync rail buttons to the restored dock visibility.
  editorRailBtn->setChecked(editorDock->isVisible());
  dictRailBtn->setChecked(dictDock->isVisible());
  settingsRailBtn->setChecked(settingsDock->isVisible());

  window.show();
  editor->focusEntry();

  const int result = app.exec();

  // Persist the docking layout and sidebar on close.
  QSettings layoutFile(AppPaths::appDataDir() + "/layout.ini", QSettings::IniFormat);
  layoutFile.setValue("dock/state", dockMgr->saveState());
  layoutFile.setValue("sidebar/state", body->saveState());
  layoutFile.setValue("sidebar/visible", sidebar->isVisible());

  nodeService->terminate();
  if (!nodeService->waitForFinished(3000)) {
    nodeService->kill();
  }

  return result;
}

EntryDefaults loadDefaults() {
  QSettings settings(AppPaths::appDataDir() + "/config.ini", QSettings::IniFormat);

  EntryDefaults defaults;
  defaults.source = settings.value("defaults/source", "").toString();
  defaults.dialect = settings.value("defaults/dialect", "").toString();
  defaults.wordforms = settings.value("defaults/wordforms", QStringList()).toStringList();
  defaults.tags = settings.value("defaults/tags", QStringList()).toStringList();

  return defaults;
}
