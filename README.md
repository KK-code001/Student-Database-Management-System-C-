# Student-Database-Management-System-C-
Overview The system stores student records — each consisting of an ID, Name, and Marks — in a pipe-delimited text file. Users interact through a numbered menu that loops until they choose to exit. All data is validated before storage and persists across sessions.
## Student Database Management System

A menu-driven command-line application written in C for managing student records. The program provides full CRUD (Create, Read, Update, Delete) functionality with file-based data persistence.

### Overview

The system stores student records — each consisting of an **ID**, **Name**, and **Marks** — in a pipe-delimited text file (`students.txt`). Users interact through a numbered menu that loops until they choose to exit.

### Features

1. **Add Student** – Insert a new record with duplicate-ID prevention and marks range validation (0–100).
2. **Display Students** – View all records in a formatted ASCII table.
3. **Search Student** – Look up a student by their unique ID.
4. **Update Student** – Modify a student's name or marks while preserving the original ID.
5. **Delete Student** – Remove a record using a safe temp-file swap strategy.
6. **Sort by Marks** – Display all students ranked by marks in descending order using `qsort`.
7. **Display Topper** – Show the student with the highest marks.
8. **Export** – Write a formatted report to `students_export.txt`.

### Technical Details

- **Language:** C (single `main.c` file, ~476 lines)
- **Storage format:** `ID|Name|Marks` per line in a plain text file
- **Memory management:** Dynamic allocation via `malloc`/`realloc` for bulk record operations; all allocations are properly freed
- **Input safety:** Dedicated `readInt`, `readFloat`, and `readString` helper functions handle buffer management and validate user input to prevent malformed data entry
- **File safety:** Delete operations use a temporary file to avoid data corruption

### Project Structure

| File | Purpose |
|------|---------|
| `main.c` | All source code (utilities, database logic, menu) |
| `students.txt` | Persistent data store |
| `students_export.txt` | Exported formatted report |
| `a.exe` | Compiled binary |

The project was originally modular (separate `.c`/`.h` files for database, utils, and extras) but was consolidated into a single file for simplicity.