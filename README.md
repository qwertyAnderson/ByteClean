// Prerequisites

// C++ Backend:
- C++ compiler (g++ with C++17 support)
- NO external dependencies (file-based storage only)

// Python GUI:
- Python 3.x
- tkinter (usually bundled with Python)

// Build Command (DLL) - CORRECT VERSION:
```bash
g++ -shared -o build/libapp.dll src/*.cpp -std=c++17
```

// Usage:
- GUI: Run `python gui/gui.py` (recommended)
- The GUI loads the DLL directly and calls C functions


// Project Structure

- src/
  - api.cpp (DLL C interface)
  - fileinfo.h (FileInfo struct definition)
  - file_storage.cpp / file_storage.h (file-based persistence to data/files.txt)
  - search.cpp / search.h (string matching algorithm)
  - sort.cpp / sort.h (merge sort algorithm)
  - traversal.cpp / traversal.h (file loading via DFS)
  - duplicate.cpp / duplicate.h (duplicate detection via content hash)
- build/
  - libapp.dll (compiled DLL)
- gui/
  - gui.py (unchanged - Tkinter GUI)
- data/
  - files.txt (auto-created on first load, plain text format)
- README.md
