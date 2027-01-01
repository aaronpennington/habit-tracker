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
  habit.name("Habit 1");
  habit.desc("Habit description 1");
  habit.goal(goal);

  Habit habit2;
  habit2.id(2);
  habit2.name("Habit 2");
  habit2.desc("Habit description 2");
  habit2.goal(goal);

  Habit habit3;
  habit3.id(3);
  habit3.name("Habit 3");
  habit3.desc("Habit description 3");
  habit3.goal(goal2);

  // Open db file
  std::string filename = "test.db";
  SQLite::Database db(filename, SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE);

  tables::drop_tables(db);
  tables::create_db_tables(db);

  // Write to goals table
  goal.write_goal_to_db(db);
  goal2.write_goal_to_db(db);

  // Write to habits table
  habit.write_habit_to_database(db);
  habit2.write_habit_to_database(db);
  habit3.write_habit_to_database(db);

  habit_tracker::create_tui(db);

  return 0;
}
