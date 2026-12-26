#pragma once

#include <ftxui/ftxui.hpp>
#include <SQLiteCpp/SQLiteCpp.h>

namespace habit_tracker {

void create_tui(SQLite::Database& db);

} // namespace habit_tracker
