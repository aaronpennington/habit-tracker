#include "tui.h"
#include "goal.h"
#include "habit.h"

using namespace ftxui;

void habit_tracker::create_tui(SQLite::Database& db) {
  auto goals = Goal::read_all_goals_from_db(db);
  Elements goal_hboxes;
  for (auto g : goals) {
    auto g_hbox = hbox({text(g.name()) | border | flex,});
    goal_hboxes.push_back(g_hbox);
  }

  auto document = vbox(std::move(goal_hboxes));

  auto screen = Screen::Create(Dimension::Full());
  Render(screen, document);
  screen.Print();

  return;
}
