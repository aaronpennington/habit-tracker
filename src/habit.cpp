#include "habit.h"

#include <iostream>

void Habit::id(int const& id) { id_ = id; }

void Habit::name(std::string const& new_name) { name_ = new_name; }

void Habit::desc(std::string const& new_desc) { desc_ = new_desc; }

void Habit::goal(Goal goal) { goal_ = goal; }

void Habit::dates(std::vector<std::chrono::year_month_day> const& new_dates) {
  dates_ = std::move(new_dates);
}

Habit Habit::read_habit_from_database(int habit_id, SQLite::Database& db) {
  try {
    SQLite::Statement query(
        db, "SELECT id, name, desc, goal_id FROM habits WHERE id = (?)");
    query.bind(1, habit_id);
    query.executeStep();

    Habit ret_habit;
    ret_habit.id(query.getColumn(0));
    ret_habit.name(query.getColumn(1));
    ret_habit.desc(query.getColumn(2));

    auto goal_id = query.getColumn(3);
    auto goal = Goal::read_goal_from_db(goal_id, db);
    ret_habit.goal(goal);

    return ret_habit;
  } catch (std::exception& e) {
    std::cerr << "SQLiteCpp exception: " << e.what() << std::endl;
    return Habit();
  }
}

std::vector<Habit> Habit::read_goal_habits_from_database(int goal_id, SQLite::Database& db) {
  std::vector<Habit> habits;

  try {
    SQLite::Statement query(db, "SELECT id, name, desc, goal_id FROM habits WHERE goal_id = (?)");
    query.bind(1, goal_id);
    while (query.executeStep()) {
      Habit h;
      h.id(query.getColumn(0));
      h.name(query.getColumn(1));
      h.desc(query.getColumn(2));

      // TODO: probably don't need to do another db read here...
      // auto g = Goal::read_goal_from_db(query.getColumn(3), db);
      // h.goal(g);

      habits.push_back(h);
    }
  } catch (std::exception& e) {
    std::cerr << "SQLiteCpp exception: " << e.what() << "\n";
  }

  return habits;
}

int Habit::write_dates_to_database(SQLite::Database& db) {
  try {
    auto rows = 0;
    for (auto date : this->dates_) {
      std::string date_str = std::format("{:%F}", date);
      SQLite::Statement query(
          db, "INSERT INTO habit_dates (habit_id, habit_date) VALUES (?, ?)");
      query.bind(1, this->id());
      query.bind(2, date_str);

      rows += query.exec();
    }
    std::cout << "Inserted " << rows << " row(s) into habit_dates table."
              << std::endl;
    return rows;
  } catch (std::exception& e) {
    std::cerr << "SQLiteCpp exception: " << e.what() << std::endl;
    return -1;
  }
}

int Habit::write_habit_to_database(SQLite::Database& db) {
  // return number of rows inserted, or -1 if unable to write
  try {
    SQLite::Statement query(
        db, "INSERT INTO habits (id, name, desc, goal_id) VALUES (?, ?, ?, ?)");
    query.bind(1, this->id());
    query.bind(2, this->name());
    query.bind(3, this->desc());
    query.bind(4, this->goal().id());

    auto rows = query.exec();
    std::cout << "Inserted " << rows << " row(s) into habits table."
              << std::endl;

    rows += write_dates_to_database(db);

    return rows;
  } catch (std::exception& e) {
    std::cerr << "SQLiteCpp exception: " << e.what() << "\n";
    return -1;
  }
  return -1;
}

std::vector<Habit> Habit::read_all_habits_from_database(SQLite::Database& db) {
  std::vector<Habit> habits;

  try {
    SQLite::Statement query(db, "SELECT id, name, desc, goal_id FROM habits");
    while (query.executeStep()) {
      Habit h;
      h.id(query.getColumn(0));
      h.name(query.getColumn(1));
      h.desc(query.getColumn(2));

      auto g = Goal::read_goal_from_db(query.getColumn(3), db);
      h.goal(g);

      habits.push_back(h);
    }
  } catch (std::exception& e) {
    std::cerr << "SQLiteCpp exception: " << e.what() << "\n";
  }

  return habits;
}

std::vector<std::chrono::year_month_day> Habit::read_dates_from_database(
    SQLite::Database& db) {
  std::vector<std::chrono::year_month_day> dates;

  try {
    SQLite::Statement query(
        db, "SELECT habit_date FROM habit_dates WHERE habit_id = (?)");
    query.bind(1, this->id());

    while (query.executeStep()) {
      // Convert string to std::chrono::year_month_day
      auto date_str = query.getColumn(0);
      std::istringstream iss{date_str};

      std::chrono::year_month_day ymd{};
      iss >> std::chrono::parse("%F", ymd);

      // Push date to vector
      if (!iss.fail() && ymd.ok()) {
        dates.push_back(ymd);
      } else {
        std::cerr << "Invalid date string while reading from database.\n";
      }
    }
  } catch (std::exception& e) {
    std::cerr << "SQLiteCpp exception: " << e.what() << "\n";
  }

  return dates;
}
