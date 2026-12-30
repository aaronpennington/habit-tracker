#include <SQLiteCpp/SQLiteCpp.h>

#include <ftxui/ftxui.hpp>
#include <iostream>

#include "goal.h"
#include "habit.h"
#include "tables.h"
#include "tui.h"

int main() {
  Goal goal;
  goal.id(1);
  goal.name("test goal");
  goal.desc("test goal desc");

  Goal goal2;
  goal2.id(2);
  goal2.name("next goal");
  goal2.desc("this is a goal description");

  Habit habit;
  habit.id(777);
  habit.name("My habit!");
  habit.desc("This habit is very important.");
  habit.goal(goal);

  // Open db file
  std::string filename = "test.db";
  SQLite::Database db(filename, SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE);

  tables::drop_tables(db);
  tables::create_db_tables(db);

  // Write and read from goals table
  goal.write_goal_to_db(db);
  Goal new_goal = goal.read_goal_from_db(1, db);
  std::cout << new_goal.id() << " " << new_goal.name() << " / "
            << new_goal.desc() << std::endl;

  goal2.write_goal_to_db(db);

  // Write and read from habits table
  habit.write_habit_to_database(db);
  Habit new_habit = habit.read_habit_from_database(habit.id(), db);
  std::cout << new_habit.id() << " " << new_habit.name() << " / "
            << new_habit.desc() << " || Belongs to goal named '"
            << new_habit.goal().name() << "' with id " << new_habit.goal().id()
            << std::endl;

  habit_tracker::create_tui(db);

  return 0;
}
