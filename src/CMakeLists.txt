add_library(Event
  events/event.cpp
  events/workshop.cpp
  events/conference.cpp
  events/training.cpp
  events/community.cpp
)
target_link_libraries(Event
  PRIVATE
  User
  Waitlist
)
target_include_directories(Event
  PUBLIC
  ${PROJECT_SOURCE_DIR}/headers
  ${PROJECT_SOURCE_DIR}/headers/events
)

add_library(Waitlist waitlist.cpp)
target_link_libraries(Waitlist
  PRIVATE
  User
)
target_include_directories(Waitlist
  PUBLIC
  ${PROJECT_SOURCE_DIR}/headers
  ${PROJECT_SOURCE_DIR}/headers/events
)

add_library(Report report.cpp)
target_include_directories(Report
  PUBLIC
  ${PROJECT_SOURCE_DIR}/headers
)

add_library(Admin admin.cpp)
target_link_libraries(Admin
  PUBLIC
  Event
  User
  Report
)
target_include_directories(Admin
  PUBLIC
  ${PROJECT_SOURCE_DIR}/headers
)

add_library(Password password.cpp)
target_include_directories(Password
  PUBLIC
  ${PROJECT_SOURCE_DIR}/headers
)

add_library(User user.cpp)
target_link_libraries(User
  PUBLIC
  Report
  Password
)
target_include_directories(User
  PUBLIC
  ${PROJECT_SOURCE_DIR}/headers
)

add_library(UI ui.cpp)
target_link_libraries(UI
  PRIVATE
  Event
)
target_include_directories(UI
  PUBLIC
  Event
  ${PROJECT_SOURCE_DIR}/headers
)

add_library(Input
  input.cpp
  registration_input.cpp
)
target_link_libraries(Input
  PRIVATE
  Event
)
target_include_directories(Input
  PUBLIC
  ${PROJECT_SOURCE_DIR}/headers
)
add_library(Storage storage.cpp)

target_link_libraries(Storage
  PUBLIC
  Event
  tinyxml2::tinyxml2
)

target_include_directories(Storage
  PUBLIC
  ${PROJECT_SOURCE_DIR}/headers
)
add_library(Accounts accounts.cpp)
target_link_libraries(Accounts
  PUBLIC
  Admin
  User
)
target_include_directories(Accounts
  PUBLIC
  ${PROJECT_SOURCE_DIR}/headers
)

add_library(Menus menus.cpp)
target_link_libraries(Menus
  PUBLIC
  Accounts
  Input
  UI
  Event
  Report
)
target_include_directories(Menus
  PUBLIC
  ${PROJECT_SOURCE_DIR}/headers
)

add_executable(runapp main.cpp)
target_link_libraries(runapp
  PRIVATE
  Event
  Waitlist
  Admin
  User
  Report
  UI
  Input
  Storage
  Accounts
  Menus
)

target_include_directories(runapp
  PUBLIC
  ${PROJECT_SOURCE_DIR}/headers
)
