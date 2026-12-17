#pragma once

#include <QString>

namespace AppPaths {

// Returns the per-OS app data directory, creating it (and migrating legacy
// db/config files out of the working directory) if needed.
QString appDataDir();

// Locates the repo's migrations/ directory relative to the executable,
// used at startup to apply pending SQL migrations.
QString migrationsDir();

}  // namespace AppPaths
