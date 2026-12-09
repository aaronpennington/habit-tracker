#pragma once

#include <SQLiteCpp/SQLiteCpp.h>

namespace tables {

void drop_tables(SQLite::Database& db) {
  try {
    db.exec("DROP TABLE IF EXISTS goals");
    std::cout << "Dropped 'goals' table" << std::endl;
    db.exec("DROP TABLE IF EXISTS habits");
    std::cout << "Dropped 'habits' table" << std::endl;
    db.exec("DROP TABLE IF EXISTS habit_dates");
    std::cout << "Dropped 'habit_dates' table" << std::endl;
  } catch (std::exception& e) {
    std::cout << "drop_tables exception: " << e.what() << std::endl;
  }
}

void create_db_tables(SQLite::Database& db) {
  // testing sqlite database transaction
  try {
    // Enable foreign key support for this connection
    db.exec("PRAGMA foreign_keys = ON;");

    // Begin transaction
    SQLite::Transaction transaction(db);

    std::string create_goal_table =
        "CREATE TABLE IF NOT EXISTS goals ("
        "   id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "   name TEXT,"
        "   desc TEXT"
        ");";

    std::string create_habit_table =
        "CREATE TABLE IF NOT EXISTS habits ("
        "   id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "   goal_id INTEGER,"
        "   name TEXT,"
        "   desc TEXT,"
        "   FOREIGN KEY(goal_id) REFERENCES goals(id)"
        ");";

    std::string create_habit_dates_table =
        "CREATE TABLE IF NOT EXISTS habit_dates ("
        "    id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "    habit_id INTEGER NOT NULL,"
        "    habit_date TEXT NOT NULL,"
        "    FOREIGN KEY(habit_id) REFERENCES habits(id) ON DELETE CASCADE"
        ");";

    db.exec(create_goal_table);
    std::cout << "Created 'goals' table" << std::endl;
    db.exec(create_habit_table);
    std::cout << "Created 'habits' table" << std::endl;
    db.exec(create_habit_dates_table);
    std::cout << "Created 'habit_dates' table" << std::endl;

    // Commit transaction
    transaction.commit();
  } catch (std::exception& e) {
    std::cout << "exception: " << e.what() << std::endl;
  }
}

}  // namespace tables
