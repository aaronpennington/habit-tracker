#include <gtest/gtest.h>
#include <string>

#include "habit.h"
#include "tables.h"

TEST(HabitTest, BasicHabit) {
  // Create habit with id, name, and description
  Habit test_habit(123, "habit_name_test", "habit_desc_test");

  EXPECT_EQ(test_habit.id(), 123);
  EXPECT_EQ(test_habit.name(), "habit_name_test");
  EXPECT_EQ(test_habit.desc(), "habit_desc_test");
}

TEST(HabitTest, HabitWithGoal) {
  // Create a goal and link a habit to it
  Goal test_goal(123, "goal name test", "goal desc test");
  Habit test_habit(456, "habit name test", "habit desc test");
  test_habit.goal(test_goal);

  EXPECT_EQ(test_habit.goal().name(), "goal name test");
  EXPECT_EQ(test_habit.goal().desc(), "goal desc test");
}

TEST(HabitTest, ReadDatabase) {
  // Remove db file if already existing
  std::filesystem::remove("habit_unit_test.db");

  // Open db file
  std::string filename = "habit_unit_test.db";
  SQLite::Database db(filename, SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE);
  tables::drop_tables(db);
  tables::create_db_tables(db);

  // Create habit (and parent goal)
  Goal goal;
  goal.id(1);
  goal.name("test goal");
  goal.desc("test goal desc");
  EXPECT_NO_THROW(goal.write_goal_to_db(db));

  Habit habit;
  habit.id(777);
  habit.name("My habit!");
  habit.desc("This habit is very important.");
  habit.goal(goal);

  // Write and read from habits table
  EXPECT_NO_THROW(habit.write_habit_to_database(db));
  Habit new_habit = habit.read_habit_from_database(habit.id(), db);

  // Verify results
  EXPECT_EQ(new_habit.id(), 777);
  EXPECT_EQ(new_habit.name(), "My habit!");
  EXPECT_EQ(new_habit.desc(), "This habit is very important.");
  EXPECT_EQ(new_habit.goal().id(), 1);
}

TEST(HabitTest, ReadAllDatabase) {
  // Remove db file if already existing
  std::filesystem::remove("habit_unit_test.db");

  // Open db file
  std::string filename = "habit_unit_test.db";
  SQLite::Database db(filename, SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE);
  tables::drop_tables(db);
  tables::create_db_tables(db);

  // Create habit (and parent goal)
  Goal goal;
  goal.id(1);
  goal.name("test goal");
  goal.desc("test goal desc");
  EXPECT_NO_THROW(goal.write_goal_to_db(db));

  Habit habit1;
  habit1.id(777);
  habit1.name("My habit!");
  habit1.desc("This habit is very important.");
  habit1.goal(goal);
  EXPECT_NO_THROW(habit1.write_habit_to_database(db));

  Habit habit2;
  habit2.id(778);
  habit2.name("My second habit!");
  habit2.desc("This habit is pretty important.");
  habit2.goal(goal);
  EXPECT_NO_THROW(habit2.write_habit_to_database(db));

  Habit habit3;
  habit3.id(1234);
  habit3.name("My third habit!");
  habit3.desc("This habit is somewhat important.");
  habit3.goal(goal);
  EXPECT_NO_THROW(habit3.write_habit_to_database(db));

  // Write and read from habits table
  std::vector<Habit> habits = Habit::read_all_habits_from_database(db);
  EXPECT_EQ(habits.size(), 3);

  // Verify results
  auto h1 = habits.at(0);
  EXPECT_EQ(h1.id(), 777);
  EXPECT_EQ(h1.name(), "My habit!");
  EXPECT_EQ(h1.desc(), "This habit is very important.");
  EXPECT_EQ(h1.goal().id(), 1);

  auto h2 = habits.at(1);
  EXPECT_EQ(h2.id(), 778);
  EXPECT_EQ(h2.name(), "My second habit!");
  EXPECT_EQ(h2.desc(), "This habit is pretty important.");
  EXPECT_EQ(h2.goal().id(), 1);

  auto h3 = habits.at(2);
  EXPECT_EQ(h3.id(), 1234);
  EXPECT_EQ(h3.name(), "My third habit!");
  EXPECT_EQ(h3.desc(), "This habit is somewhat important.");
  EXPECT_EQ(h3.goal().id(), 1);
}

TEST(HabitTest, ReadDates) {
  using namespace std::chrono;
  // Remove db file if already existing
  std::filesystem::remove("habit_unit_test.db");

  // Open db file
  std::string filename = "habit_unit_test.db";
  SQLite::Database db(filename, SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE);
  tables::drop_tables(db);
  tables::create_db_tables(db);

  // Create habit (and parent goal)
  Goal goal(1, "test goal", "test goal desc");
  EXPECT_NO_THROW(goal.write_goal_to_db(db));

  Habit habit(777, "My habit", "Habit1 desc");
  habit.goal(goal);

  std::vector<std::chrono::year_month_day> dates;
  constexpr auto ymd1 = std::chrono::year_month_day(2026y, std::chrono::November, 30d);
  constexpr auto ymd2 = std::chrono::year_month_day(2026y, std::chrono::December, 6d);
  const auto ymd3 = std::chrono::year_month_day(std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now()));
  dates.push_back(ymd1);
  dates.push_back(ymd2);
  dates.push_back(ymd3);

  habit.dates(dates);
  EXPECT_NO_THROW(habit.write_habit_to_database(db));

  auto new_habit = Habit::read_habit_from_database(777, db);
  EXPECT_EQ(new_habit.id(), 777);

  const auto new_dates = new_habit.read_dates_from_database(db);
  EXPECT_EQ(new_dates.size(), 3);

  auto new_ymd1 = new_dates.front();
  EXPECT_EQ(new_ymd1.year(), 2026y);
  EXPECT_EQ(new_ymd1.month(), std::chrono::November);
  EXPECT_EQ(new_ymd1.day(), 30d);

  auto new_ymd2 = new_dates.at(1);
  EXPECT_EQ(ymd2.year(), 2026y);
  EXPECT_EQ(ymd2.month(), std::chrono::December);
  EXPECT_EQ(ymd2.day(), 6d);

  auto new_ymd3 = new_dates.back();
  const std::chrono::time_point now{std::chrono::system_clock::now()};
  const std::chrono::year_month_day current_ymd{std::chrono::floor<std::chrono::days>(now)};
  EXPECT_EQ(ymd3.year(), current_ymd.year());
  EXPECT_EQ(ymd3.month(), current_ymd.month());
  EXPECT_EQ(ymd3.day(), current_ymd.day());
}
