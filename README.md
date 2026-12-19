# Contacts Management System in C++

## Project Overview

The **Contacts Management System** is an advanced console-based application developed in C++ as part of an Object-Oriented Programming (OOP) Lab project.

The application provides an interactive platform to store, organize, search, and manage personal contacts. It demonstrates the practical implementation of Object-Oriented Programming principles, dynamic memory management, contact grouping, sorting, duplicate merging, timestamped search history, and persistent file storage.

## Features

- **Contact Management:** Add, view, update, and delete contacts with automatically generated unique IDs.
- **Address Management:** Store house, street, city, and country details using a dedicated `Address` class.
- **Operator Overloading:** Implements stream insertion (`<<`) and extraction (`>>`) operators for address handling.
- **Group Management:** Create named groups, add or remove contacts, and display group details and members.
- **Group List Management:** Organize and manage contact groups using dedicated group-list classes.
- **Sorting System:** Display contacts in their original order or sort them by first name or last name.
- **Duplicate Merging:** Detect and merge exact duplicate contact entries.
- **Standard Search:** Search contacts by first name, last name, mobile number, address, or unique contact ID.
- **Advanced Search:** Perform substring matching and ordered keyword/character searches across contact attributes.
- **Timestamped Search History:** Maintain a record of search queries with their exact date and time.
- **File Persistence:** Load previously saved contacts and store changes using external data files.
- **Dynamic Memory Allocation:** Automatically resize internal contact, group, and search history arrays when capacity is reached.
- **Phone Number Validation:** Validate 11-digit mobile numbers.

## Technologies Used

| Technology | Details |
|---|---|
| Programming Language | C++ |
| Compiler | Microsoft Visual C++ (MSVC) |
| IDE | Microsoft Visual Studio |
| Libraries | iostream, string, fstream, iomanip, limits, ctime |
| Platform | Windows |

## Project Structure

```text
Contacts-Management-System-CPP/
│
├── Address.cpp
├── Address.h
│
├── Contact.cpp
├── Contact.h
│
├── ContactsBook.cpp
├── ContactsBook.h
│
├── Group.cpp
├── Group.h
│
├── Group_List.cpp
├── Group_List.h
│
├── Main.cpp
│
├── contacts_record
├── groups_out
├── Search_record
│
├── Project45.vcxproj
│
└── README.md
```

## File Descriptions

| File | Description |
|---|---|
| `Address.cpp` / `Address.h` | Manages address attributes, equality checks, copying, and stream operators. |
| `Contact.cpp` / `Contact.h` | Defines the Contact class, unique IDs, phone number validation, and address composition. |
| `ContactsBook.cpp` / `ContactsBook.h` | Implements contact management, sorting, searching, duplicate merging, file handling, and search history. |
| `Group.cpp` / `Group.h` | Handles named contact groups and group-related operations. |
| `Group_List.cpp` / `Group_List.h` | Implements group-list management functionality. |
| `Main.cpp` | Contains the main function and program execution/menu interface. |
| `contacts_record` | Stores saved contact records. |
| `groups_out` | Stores group-related data/output. |
| `Search_record` | Stores timestamped search history records. |
| `Project45.vcxproj` | Visual Studio project configuration file. |

## Object-Oriented Programming Concepts

This project demonstrates the practical implementation of the following OOP concepts:

- Classes and Objects
- Encapsulation and Data Hiding
- Constructors and Destructors
- Static Data Members
- Composition and Object Relationships
- Pointer-Based Object Management
- Operator Overloading (`<<`, `>>`)
- Dynamic Memory Allocation
- File Handling and Data Persistence
- Sorting and Searching Algorithms
- Modular Programming using Header (`.h`) and Source (`.cpp`) Files

## Learning Outcomes

Developing this project provided practical experience in designing a multi-file C++ application, implementing object-oriented relationships, managing dynamic memory, handling persistent data, and developing structured contact management operations.

It strengthened the understanding of OOP principles and their application in building modular, interactive, and maintainable software systems.

## Author

**Abdul Manan**

GitHub: [@abdulmanan-48](https://github.com/abdulmanan-48)

**Course:** Object-Oriented Programming (OOP) Lab
