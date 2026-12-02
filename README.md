# event-management-system-project

## Data Stored
### Events
- Event name
- Date and time
- Location
- Duration
- Capacity

### Participants
- Name

## Functionality
- Create events
- Capacity management
- Waitlist management
- Participant cancellation
- Reporting and admin capabilities
## Requirements

- CMake 3.23 or newer
- A C++ compiler that supports C++26
- Internet connection for downloading GoogleTest during the initial setup

## How to Build and Run

### 1. Build the project

Open a terminal in the project folder and run:

```bash
cmake -S . -B build-tests
cmake --build build-tests
```

### 2. Run the application

```bash
./build-tests/src/runapp
```

The application displays a menu where users can create,
display, and edit events.

### 3. Run the tests

```bash
ctest --test-dir build-tests --output-on-failure
```

The project uses GoogleTest to test its functionality.
## Project Directory Structure

The project is organized into separate folders for the main code, header files, and tests.

```text
event-management-system-project/
├── headers/
│   ├── admin.hpp
│   ├── event.hpp
│   ├── input.hpp
│   ├── report.hpp
│   ├── ui.hpp
│   ├── user.hpp
│   └── waitlist.hpp
├── src/
│   ├── CMakeLists.txt
│   ├── admin.cpp
│   ├── event.cpp
│   ├── input.cpp
│   ├── main.cpp
│   ├── report.cpp
│   ├── ui.cpp
│   ├── user.cpp
│   └── waitlist.cpp
├── test/
│   ├── shared/
│   ├── test_event/
│   ├── test_event_waitlist/
│   ├── test_user_admin/
│   └── test_user_participant/
├── CMakeLists.txt
├── Makefile
├── build.sh
├── runapp.sh
├── test.sh
└── README.md
```

### What Each Folder Contains

- **`headers/`** contains the C++ header files where classes and functions are declared.
- **`src/`** contains the C++ source files that implement the application's features.
- **`test/`** contains GoogleTest test cases for events, participants, waitlists, and admin functionality.
- **`CMakeLists.txt`** configures how the project is built.
- **`build.sh`, `runapp.sh`, and `test.sh`** are scripts for building, running, and testing the project.
- **`README.md`** explains the project and how to use it.

## Class Dependency Chart

This diagram shows the main class relationships in the Event Management System.

```mermaid
classDiagram
    User <|-- Participant
    User <|-- Administrator
    Waitlist <|-- Event

    Event ..> User : includes
    Waitlist ..> User : includes
    Administrator ..> Event : includes
    Administrator ..> Report : includes

    class User
    class Participant
    class Administrator
    class Waitlist
    class Event
    class Report
```

The solid arrows show inheritance between classes.
The dotted arrows show header dependencies.
## Data Collected and Stored

Our Event Management System keeps track of information about events and users.

### Event Information

For each event, the program stores:

- Event name
- Maximum number of participants
- Start and end date and time
- Location (building and room)
- Event duration
- Registered participants

### User and Participant Information

The User class stores details like name, username, password, role, login status, warnings, and whether a user is banned.

The Participant class also keeps track of different participant types for workshops, conferences, training, and community events.

### Waitlist Information

When an event is full, the waitlist can keep track of participants waiting for a spot.

### How Data Is Stored

Right now, the application stores data in memory while the program is running. It uses C++ containers like `std::vector` and `std::forward_list` to manage participants.

The project does not currently save this information to a file or database. This means that when the program closes, the information is lost.

Adding permanent data storage is something that could be improved in the future.
