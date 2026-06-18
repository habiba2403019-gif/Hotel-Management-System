# Hotel Management System 🏨

## Project Overview

This project is a **Hotel Management System** developed using **C++** to automate and manage hotel operations efficiently.

The system provides functionalities for room booking, check-in, check-out, billing calculation, room management, and reservation handling while storing all hotel data in CSV format for persistence.

The project demonstrates the use of **data structures**, **file handling**, **modular programming**, and **input validation** to simulate a real-world hotel management environment.

---

## Project Idea

The goal of this project is to develop a hotel management system that:

* Manages room reservations
* Handles guest check-in and check-out
* Calculates customer billing automatically
* Tracks room availability in real time
* Allows room addition and booking cancellation
* Stores data permanently using CSV files
* Validates dates, names, and booking information

---

## Features

✅ Book hotel rooms
✅ Cancel room reservations
✅ Add new rooms to the system
✅ Check-in functionality
✅ Check-out functionality
✅ Automatic bill calculation
✅ Real-time room availability tracking
✅ Date validation system
✅ Customer name validation
✅ CSV file storage and retrieval
✅ Persistent hotel data management
✅ Menu-driven console application

---

## Technologies Used

### Software

* C++
* Visual Studio Code
* Git
* GitHub

### Programming Language

* C++

### Storage

* CSV File System

---

## Project Structure

```bash
Hotel-Management-System/

│
├── Source_Code/
│   └── hotel_management.cpp
│
├── Data/
│   └── HotelManagement.csv
│
├── Documentation/
│   └── documentation.docx
│
└── README.md
```

---

## System Workflow

The system works according to the following process:

1. User opens the hotel management system
2. System displays available menu options
3. User selects an operation
4. System checks room availability
5. Booking information is validated
6. Reservation is saved to CSV file
7. Guest can check in or check out
8. Bill is calculated based on stay duration
9. Room status updates automatically
10. Data is saved permanently for future use

---

## Main Functionalities

The system contains several important functions:

### Booking System

* Book available rooms
* Generate booking records
* Validate reservation dates
* Prevent double booking

### Room Management

* Add new rooms
* Manage up to 300 rooms
* Store room type and pricing

### Billing System

* Calculate charges based on number of days stayed
* Generate customer billing information

### Validation System

* Validate date format
* Validate end date after start date
* Validate customer names

### Check-In / Check-Out

* Process guest check-in
* Process guest check-out
* Update room occupancy status automatically

### File Management

* Save data to CSV file
* Read and update hotel records
* Persistent data storage

---

## Data Structures Used

The project uses:

* `struct Room` → Stores room information
* `enum Beds` → Defines bed types
* `enum PaymentMethod` → Defines payment options
* `rooms[300]` → Stores hotel room records in an array

---

## C++ Implementation

The project source code is written in **C++**.

Main source file:

```cpp
hotel_management.cpp
```

The code uses:

* Functions
* Structures (`struct`)
* Enumerations (`enum`)
* Arrays
* File handling (`fstream`)
* CSV data storage
* Input validation
* Conditional statements
* Loops for menu navigation

---

## Documentation

The complete project documentation is included in:

`Documentation/documentation.docx`

It contains:

* System architecture
* Module overview
* Data structures used
* Compilation requirements
* Function explanations
* Input and output test cases
* Corner cases
* System design explanation

---

## CSV Data Storage

Hotel data is stored in:

```text
Data/HotelManagement.csv
```

The CSV file stores:

* Room number
* Room type
* Booking information
* Customer details
* Room status
* Reservation records

---

## How to Run the Project

1. Open the project in Visual Studio Code
2. Open the C++ source code file

```cpp
hotel_management.cpp
```

3. Compile using a C++ compiler

Example:

```bash
g++ hotel_management.cpp -o hotel
```

4. Run the program

```bash
./hotel
```

5. Use the menu to perform operations such as:

* Book Room
* Add Room
* Delete Reservation
* Check In
* Check Out
* Calculate Bill

---

## Future Improvements

Possible future upgrades include:

* Graphical User Interface (GUI)
* Database integration using MySQL
* Online reservation system
* User login system
* Payment gateway integration
* Admin dashboard
* Multi-hotel management support

---

## Project Summary

This project demonstrates how **C++ programming** can be used to build a complete hotel management system.

It automates booking, billing, room management, check-in, and check-out processes while using CSV files for data persistence.

The project focuses on efficient system design, modular programming, and real-world management system implementation.
