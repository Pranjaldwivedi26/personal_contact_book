# Personal Contact Book

A simple command-line contact manager written in C. Contacts are stored locally in a plain-text file.

This project was developed as a semester-end project.

## Features

- Add a contact with a name, phone number, and email address
- Display all saved contacts
- Search contacts by name, case-insensitively
- Update a contact's details
- Delete a contact

## Build

Use any C compiler. With GCC or Clang:

```sh
cc -Wall -Wextra personal_contact_book.c -o personal_contact_book
```

## Run

```sh
./personal_contact_book
```

The program creates `contacts.txt` in its current directory when you save your first contact. This file contains your contact data and is intentionally not included in the repository.

## Menu

1. Add New Contact
2. Display All Contacts
3. Search Contact by Name
4. Update Contact Details
5. Delete Contact
6. Exit
