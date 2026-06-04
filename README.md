# 📒 Address Book Management System

A console-based contact management system written in **C**, built as part of the Emertxe Advanced Embedded Systems & C Programming curriculum (Skill India / NSDC — QP ELE/Q1501).

---

## 📌 Features

| # | Feature |
|---|---------|
| 1 | Create a new contact (Name, Phone, Email) |
| 2 | Search contact by Name / Phone / Email |
| 3 | Edit an existing contact |
| 4 | Delete a contact |
| 5 | List all contacts with sorting (Name / Phone / Email) |
| 6 | Save contacts to file |
| 7 | Auto-load contacts from CSV on startup |

---

## 🗂️ Project Structure

```
AddressBook/
├── main.c          → Menu-driven entry point
├── contact.c       → Core CRUD logic + validation
├── contact.h       → Structs & function declarations
├── file.c          → CSV file save/load operations
├── file.h          → File function declarations
├── contacts.csv    → Persistent data storage (auto-generated)
├── Makefile        → Build configuration
└── README.md       → Project documentation
```

---

## 🔧 Build & Run

### Prerequisites
- GCC compiler
- Linux / Unix environment (uses `strcasecmp` from `<strings.h>`)

### Compile
```bash
make
```

### Run
```bash
./addressbook
# or
make run
```

### Clean build artifacts
```bash
make clean
```

---

## 🧠 Key Concepts Used

- **Structures** — `Contact` and `AddressBook` structs for data modeling
- **Arrays of Structs** — Static array of up to 100 contacts (`MAX_CONTACTS`)
- **File Handling** — `fopen`, `fprintf`, `fscanf`, `fclose` with CSV format
- **Input Validation** — Name (alphabets only), Phone (10 digits, unique), Email (`@`, `.`, lowercase, unique)
- **String Functions** — `strcpy`, `strcmp`, `strcasecmp`, `strchr`, `strlen`
- **Bubble Sort** — In-place sorting by Name / Phone / Email
- **Modular Programming** — Separate `.c`/`.h` files for contacts and file handling
- **Pointer to Struct** — Functions receive `AddressBook *` for in-place modification

---

## 📋 Sample Run

```
Contacts Loaded Successfully. Total: 3

========= Address Book Menu ==========
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save contacts
7. Exit
======================================
Enter your choice: 1

Enter Name: Alice
Enter Phone (10 digits): 9123456780
Enter Email: alice@gmail.com
Contact has been Successfully created
```

---

## 📁 CSV File Format (`contacts.csv`)

```
4
Bob,9012345678,bob@gmail.com
John,9876543210,john@gmail.com
Alice,9123456780,alice@gmail.com
Suraj,6364248582,surajreddy@gmail.com
```

First line = total contact count. Each subsequent line = `name,phone,email`.

---

## ⚠️ Limitations / Known Constraints

- Maximum 100 contacts (compile-time constant `MAX_CONTACTS`)
- No dynamic memory allocation (static array design)
- `strcasecmp` is POSIX — not available on Windows without a compatibility layer
- Phone field stored as string (leading zeros preserved; no arithmetic)

---

## 👩‍💻 Author

**Suchithra S**  
B.E. Electronics & Communication Engineering — Gopalan College of Engineering & Management (VTU), 2025  
Advanced Embedded Systems Training — Emertxe Information Technologies  
GitHub: [github.com/suchithrasr](https://github.com/suchithrasr)  
LinkedIn: [linkedin.com/in/suchithrasr](https://linkedin.com/in/suchithrasr)