# Phonebook App

A simple C++20 command-line phonebook built with a custom Binary Search Tree (BST). It supports adding contacts, searching by name, viewing all contacts in sorted order, and saving data to disk so entries persist between sessions.

## Features

- Custom BST for contact storage and alphabetical ordering.
- Search and insert by contact name.
- In-order traversal to display all contacts.
- File-based persistence with `phonebook.txt`.
- Console menu with basic input handling.

## Requirements

- macOS, Linux, or Windows
- C++20-compatible compiler
- CMake 3.20 or newer

## Build and Run

From the project root:

```bash
cmake -S . -B build
cmake --build build
./build/phonebook
```

On Windows, run the executable from the build output folder, for example:

```bash
build\Debug\phonebook.exe
```

## Usage

After launching the app, use the menu to:

1. Add a contact
2. Search for a contact by name
3. View all contacts
4. Exit

Contacts are automatically loaded from `phonebook.txt` when the app starts and saved back to the same file when changes are made or when the app exits.

## Project Structure

```text
.
├── CMakeLists.txt
├── include/
│   ├── Contact.h
│   └── PhonebookBST.h
├── src/
│   ├── main.cpp
│   └── PhonebookBST.cpp
└── phonebook.txt
```

## Notes

- Contact names are used as the BST key.
- Adding an existing name updates the stored phone number.
- The app stores each contact as `name|phone_number` in the data file.