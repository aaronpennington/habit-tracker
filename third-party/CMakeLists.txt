include(FetchContent)

# SQLite library
FetchContent_Declare(
    SQLiteCpp
    GIT_REPOSITORY https://github.com/srombauts/sqlitecpp
    GIT_TAG        3.4.0
)

# Disable building SQLiteCpp's own tests and examples
set(SQLITECPP_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SQLITECPP_BUILD_TESTS OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(SQLiteCpp)
message("Building SQLiteCpp...")
target_link_libraries(habit_core PUBLIC SQLiteCpp sqlite3 pthread dl)

# googletest library
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG 063de7e9578f82b369302001269680b4b1553359 # release-1.18.0
)
FetchContent_MakeAvailable(googletest)

# FTXUI
FetchContent_Declare(
  ftxui
  GIT_REPOSITORY https://github.com/arthursonzogni/ftxui.git
  GIT_TAG v7.0.3)
FetchContent_MakeAvailable(ftxui)

target_link_libraries(habit_core PUBLIC ftxui::ftxui)
