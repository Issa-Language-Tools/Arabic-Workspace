# SQLite (vendored)

- **Version:** 3.54.1
- **Source:** <https://www.sqlite.org/2026/sqlite-amalgamation-3540100.zip>
- **Files:** `sqlite3.c`, `sqlite3.h` (official amalgamation)

Bundled into the build (`CMakeLists.txt`) so the project doesn't depend on a
system SQLite3 install (`find_package(SQLite3)` was removed).

To update: download a newer `sqlite-amalgamation-*.zip`, extract it, and replace
these two files.
