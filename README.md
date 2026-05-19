# 📚 Library Management System

A file-based Library Management System built in **C++** that manages Books and Authors using **Primary and Secondary Indexing** with efficient binary search and a First-Fit deletion strategy.

---

## 🗂️ Project Structure

```
LibrarySystem/
├── src/
│   ├── main.cpp           # Entry point — main menu, BookMenu, AuthorMenu
│   ├── Book.h             # Book struct + all book operations (CRUD)
│   ├── Author.h           # Author struct + all author operations (CRUD)
│   ├── primaryindex.h     # PrimaryIndexManager — binary search index
│   └── secondaryindex.h   # SecondaryIndexManager — key-based lookup
└── data/                  # Auto-generated data files (created at runtime)
    ├── Books.txt
    ├── Authors.txt
    ├── PrimaryIndexBooks.txt
    ├── PrimaryIndexAuthor.txt
    ├── SecondaryIndexBooks.txt
    └── SecondaryIndexAuthor.txt
```

---

## ⚙️ How It Works

### Storage
Records are stored as **variable-length binary records** in flat files. Each record stores field lengths before the actual data, so no space is wasted on fixed-size padding.

### Indexing
- **Primary Index** — maps each record's ID to its file offset. Kept sorted for O(log n) binary search.
- **Secondary Index** — maps a string key (Title / Name) to the record's ID, enabling name-based lookups.

### Deletion (Avail List)
Deleted records are **not physically removed**. Instead, a linked list of deleted slots (the *avail list*) is maintained inside the file itself. The file header stores the offset of the first deleted record.

### Insertion (First-Fit Strategy)
When adding a new record, the system walks the avail list and reuses the **first deleted slot that is large enough**. If no suitable slot is found, the record is appended to the end of the file.

---

## 🚀 Features

| Feature | Books | Authors |
|---|---|---|
| Add record | ✅ | ✅ |
| Display all | ✅ | ✅ |
| Display top 5 by ID | ✅ | ✅ |
| Search by ID | ✅ | ✅ |
| Search by name | ✅ | ✅ |
| Update by ID | ✅ | ✅ |
| Update by name | ✅ | ✅ |
| Delete by ID | ✅ | ✅ |
| Delete by name | ✅ | ✅ |
| View avail list | ✅ | — |

---

## 🛠️ Build & Run

**Requirements:** C++17, Visual Studio (Windows) or g++ (Linux/Mac)

**Visual Studio:**
1. Create a new Empty C++ Project
2. Add all files from `src/` to the project
3. Build and run

**g++ (Linux/Mac):**
```bash
cd src
g++ -std=c++17 main.cpp -o LibrarySystem
./LibrarySystem
```

> **Note:** The program must be run from the `data/` directory, or the data files must be in the same directory as the executable so they can be opened correctly.

---

## 📌 Notes

- IDs must be unique; the system validates this on input.
- Data files are created automatically on first run.
- Index files are loaded into memory on startup and saved back to disk on exit.
