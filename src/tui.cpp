#include <memory>
#include <utility>
#include <vector>
#include <iostream>

#include "ftxui/component/app.hpp"
#include "ftxui/component/captured_mouse.hpp"
#include "ftxui/component/component.hpp"
#include "ftxui/component/component_base.hpp"
#include "ftxui/dom/elements.hpp"

#include "tui.h"
#include "goal.h"
#include "habit.h"

using namespace ftxui;

// Take a list of component, display them vertically, one column shifted to the
// right.
Component Inner(std::vector<Component> children) {
  Component vlist = Container::Vertical(std::move(children));
  return Renderer(vlist, [vlist] {
    return hbox({
        text(" "),
        vlist->Render(),
    });
  });
}

Component Empty() {
  return std::make_shared<ComponentBase>();
}

void habit_tracker::create_tui(SQLite::Database& db) {
  auto screen = ScreenInteractive::TerminalOutput();

  auto goals = Goal::read_all_goals_from_db(db);
  Components goal_elements;
  for (auto g : goals) {
    auto habits = std::make_shared<std::vector<Habit>>(
        Habit::read_goal_habits_from_database(g.id(), db));

    auto text_child = Renderer([habits] {
      Elements line_elements;
      for (const auto& line : *habits) {
        line_elements.push_back(text(line.name()));
      }
      return hbox({
          text("  "),  // Left indentation
          vbox(std::move(line_elements))
      });
    });

    auto g_element = Collapsible(g.name(), text_child);
    goal_elements.push_back(g_element);
  }

  auto vert_container = Container::Vertical(goal_elements);

  screen.Loop(vert_container);

  return;
}
