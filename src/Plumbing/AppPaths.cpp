#include "AppPaths.hpp"

#include <QCoreApplication>
#include <QDir>
#include <QStandardPaths>

namespace AppPaths {

QString appDataDir() {
  QString dir =
    QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
  if (dir.isEmpty()) {
    dir = QDir::homePath() + "/.language-workspace";
  }

  QDir().mkpath(dir);
  return dir;
}

QString migrationsDir() {
  QDir dir(QCoreApplication::applicationDirPath());

  for (int i = 0; i < 6; ++i) {
    if (QDir(dir.filePath("migrations")).exists()) {
      return dir.absoluteFilePath("migrations");
    }
    if (!dir.cdUp()) break;
  }

  if (QDir("migrations").exists()) {
    return QDir("migrations").absolutePath();
  }

  return QString();
}

}  // namespace AppPaths
