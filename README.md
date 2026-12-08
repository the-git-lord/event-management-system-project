# Event Management System

## Project Overview

The Event Management System is a C++ application designed
to help event organizers manage events, participant
registrations, capacity, cancellations, and waitlists.

The system provides separate menus for administrators
and participants and saves important data so that it
can be accessed after restarting the application.

## Team Members

- Aditi Jitta
- Raghav
- Kesh

## Functionality

### Administrator

- Log in and log out
- Create, display, edit, and delete events
- Manage event capacity
- View registered and waitlisted participants
- Review and handle user reports
- Warn, ban, and unban participants

### Participant

- Create an account with a unique username
- Log in and log out
- View available events
- Register for events
- Automatically join the waitlist when an event is full
- Cancel registrations or waitlist entries
- View registered events
- View waitlist positions
- View cancellation history
- Report other users

### Waitlist Management

- Regular and priority waitlists
- Waitlist capacity management
- Automatic promotion when a registered participant cancels
- Priority participants are promoted before regular participants
- Duplicate registration prevention
- Cancellation history tracking

### Event Categories

The system supports four event categories:

- Workshop
- Conference
- Training
- Community

## Requirements

- CMake 3.23 or newer
- A C++ compiler that supports C++26
- Git
- Internet connection for initial dependency downloads

The project uses GoogleTest for automated testing
and TinyXML2 for XML data storage.

Both dependencies are downloaded through CMake.

## How to Build and Run

### 1. Build the Project

Open a terminal in the project directory and run:

```bash
cmake -S . -B build
cmake --build build
```

### 2. Run the Application

```bash
./build/src/runapp
```

Alternatively:

```bash
./runapp.sh
```

The application displays a welcome screen where users
can log in, create a participant account, or exit.

### 3. Administrator Login

A default administrator account is created when no
administrator account exists.

For local demonstration purposes:

- Username: admin
- Password: admin123

These default credentials are intended for demonstration
and are not suitable for production use.

### 4. Run Automated Tests

```bash
ctest --test-dir build --output-on-failure
```

Alternatively:

```bash
./test.sh
```

## Data Collected and Stored

### Event Information

- Event name
- Event category
- Start and end date and time
- Location (building and room)
- Event duration
- Maximum capacity
- Registered participants
- Regular waitlist
- Priority waitlist
- Cancellation history

### User Information

- Name
- Unique username
- Password salt and hash
- User role
- Warning count
- Ban status

Plain-text passwords are not stored.

The Participant class also supports participant types
for workshops, conferences, training, and community events.

## Data Persistence

The application uses two files to preserve data.

### events.xml

Stores event information, registered participants,
regular and priority waitlists, and cancellation history.

XML data is saved using TinyXML2 and loaded when
the application starts.

### users.txt

Stores account information, password hashes and salts,
user roles, warnings, and ban status.

Event and account information can be restored after
closing and restarting the application.

## Project Directory Structure

```text
event-management-system-project/
├── .github/
│   └── workflows/
├── headers/
│   ├── events/
│   ├── accounts.hpp
│   ├── admin.hpp
│   ├── input.hpp
│   ├── menus.hpp
│   ├── password.hpp
│   ├── registration_input.hpp
│   ├── report.hpp
│   ├── storage.hpp
│   ├── ui.hpp
│   ├── user.hpp
│   └── waitlist.hpp
├── src/
│   ├── events/
│   ├── accounts.cpp
│   ├── admin.cpp
│   ├── input.cpp
│   ├── main.cpp
│   ├── menus.cpp
│   ├── password.cpp
│   ├── registration_input.cpp
│   ├── report.cpp
│   ├── storage.cpp
│   ├── ui.cpp
│   └── CMakeLists.txt
├── test/
│   ├── shared/
│   ├── test_accounts/
│   ├── test_event/
│   ├── test_event_waitlist/
│   ├── test_registration/
│   ├── test_storage/
│   ├── test_user_admin/
│   ├── test_user_participant/
│   └── test_user_security/
├── CMakeLists.txt
├── Makefile
├── build.sh
├── runapp.sh
├── test.sh
└── README.md
```

## Software Architecture

- User: Manages user information and authentication.
- Participant: Represents users who register for events.
- Administrator: Handles administrative actions and reports.
- Event: Manages event details, capacity, and registrations.
- Waitlist: Manages waiting participants and cancellations.
- AccountManager: Manages user accounts and account persistence.
- Password: Handles password hashing and verification.
- XMLStorage: Saves and loads event information.
- RegistrationInput: Handles registration and cancellation.
- Menus: Connects application functionality to user menus.
- UI and Input: Handle display and user input.
- ReportBoard: Manages user reports.

## Class Dependency Chart

```mermaid
classDiagram
    User <|-- Participant
    User <|-- Administrator
    Waitlist <|-- Event

    Event <|-- Workshop
    Event <|-- Conference
    Event <|-- Training
    Event <|-- Community

    Event ..> User
    Waitlist ..> User
    Administrator ..> Event
    Administrator ..> Report
    AccountManager ..> User
    AccountManager ..> Administrator
    XMLStorage ..> Event
    RegistrationInput ..> Event
    RegistrationInput ..> User
    Menus ..> AccountManager
    Menus ..> RegistrationInput
    Menus ..> ReportBoard
```

## Testing and Continuous Integration

The project uses GoogleTest for automated testing.

Tests cover:

- Event creation and validation
- Event categories
- Participant registration
- Duplicate registration prevention
- Waitlist management and promotion
- Cancellation history
- Administrator actions
- User reporting
- Password hashing and authentication
- Account management and persistence
- XML data persistence

The latest verified local test run passed all 146 tests.

GitHub Actions is used for continuous integration
to automatically build and test the project.

## Known Limitations and Future Improvements

- The application currently uses a terminal-based interface.
- User reports are not currently persisted between sessions.
- A graphical user interface could be added in the future.
- Additional event search and filtering options could be added.
- Authentication security could be improved for production use.