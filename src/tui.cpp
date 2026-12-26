#include "tui.h"
#include "goal.h"
#include "habit.h"

using namespace ftxui;

void habit_tracker::create_tui(SQLite::Database& db) {
  auto goal = Goal::read_all_goals_from_db(db).at(0);
  auto document = vbox({
      hbox({
          text(goal.name()) | border | flex,
          // text("two") | border | flex,
          // text("three") | border | flex,
      }),

      gauge(0.25) | color(Color::Red),
      gauge(0.50) | color(Color::White),
      gauge(0.75) | color(Color::Blue),
  });

  auto screen = Screen::Create(Dimension::Full());
  Render(screen, document);
  screen.Print();

  return;
}
