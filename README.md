// Prerequisites

// C++ Backend:
- C++ compiler (g++ with C++17 support)
- SQLite3 development libraries (sqlite3.h and libsqlite3)

// Python GUI:
- Python 3.x
- tkinter (usually bundled with Python)

// Build Command (DLL):
```bash
g++ -shared -o build/libapp.dll src/*.cpp -std=c++17 -lsqlite3
```

// Usage:
- GUI: Run `python gui/gui.py` (recommended)
- The GUI loads the DLL directly and calls C functions


// Project Structure

- src/
  - main.cpp
  - api.cpp (DLL C interface)
  - database.cpp / database.h (storage only - SELECT only)
  - search.cpp / search.h (string matching algorithm)
  - sort.cpp / sort.h (merge sort algorithm)
  - traversal.cpp / traversal.h (file loading)
  - duplicate.cpp / duplicate.h (duplicate detection)
- build/
  - libapp.dll (compiled DLL)
- gui/
  - gui.py
- data/
  - files.db
- README.md

// Database Schema

```sql
CREATE TABLE IF NOT EXISTS FILES(
ID INTEGER PRIMARY KEY AUTOINCREMENT,
NAME TEXT,
PATH TEXT UNIQUE,
SIZE INTEGER,
DATE INTEGER
);
```