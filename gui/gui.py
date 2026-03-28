import os
import ctypes
import tkinter as tk
from tkinter import filedialog, ttk

# Load DLL
dll_path = None
base_dir = os.path.dirname(os.path.abspath(__file__))
for candidate in [os.path.join(base_dir, "..", "build", "libapp.dll")]:
    if os.path.exists(candidate):
        dll_path = candidate
        break

lib = None
if dll_path:
    lib = ctypes.CDLL(dll_path)
    lib.load_files.argtypes = [ctypes.c_char_p]
    lib.load_files.restype = None
    lib.display_files.argtypes = []
    lib.display_files.restype = ctypes.c_char_p
    lib.search_files.argtypes = [ctypes.c_char_p]
    lib.search_files.restype = ctypes.c_char_p
    lib.sort_files.argtypes = [ctypes.c_char_p]
    lib.sort_files.restype = ctypes.c_char_p
    lib.find_duplicates.argtypes = []
    lib.find_duplicates.restype = ctypes.c_char_p

# GUI
root = tk.Tk()
root.title("ByteClean")
root.geometry("1000x700")

main = tk.Frame(root)
main.pack(fill=tk.BOTH, expand=True, padx=5, pady=5)

# Sidebar
sidebar = tk.Frame(main)
sidebar.pack(side=tk.LEFT, fill=tk.Y, padx=(0, 10))

def load_files():
    if not lib:
        return
    folder = filedialog.askdirectory()
    if folder:
        lib.load_files(folder.encode('utf-8'))
        output.delete("1.0", tk.END)
        output.insert(tk.END, f"Loaded: {folder}")

def display_files():
    if not lib:
        return
    result = lib.display_files()
    output.delete("1.0", tk.END)
    output.insert(tk.END, result.decode('utf-8') if result else "No data")

def find_duplicates():
    if not lib:
        return
    result = lib.find_duplicates()
    output.delete("1.0", tk.END)
    output.insert(tk.END, result.decode('utf-8') if result else "No data")

def search():
    if not lib:
        return
    keyword = search_entry.get().strip()
    if not keyword:
        output.delete("1.0", tk.END)
        output.insert(tk.END, "Enter keyword")
        return
    result = lib.search_files(keyword.encode('utf-8'))
    output.delete("1.0", tk.END)
    output.insert(tk.END, result.decode('utf-8') if result else "No results")

def sort_files():
    if not lib:
        return
    result = lib.sort_files(sort_combo.get().encode('utf-8'))
    output.delete("1.0", tk.END)
    output.insert(tk.END, result.decode('utf-8') if result else "No data")

tk.Button(sidebar, text="Load Files", command=load_files, width=15).pack(pady=3)
tk.Button(sidebar, text="Display Files", command=display_files, width=15).pack(pady=3)
tk.Button(sidebar, text="Find Duplicates", command=find_duplicates, width=15).pack(pady=3)

tk.Label(sidebar, text="Search:", font=("Arial", 9)).pack(pady=(10, 3), anchor=tk.W)
search_entry = tk.Entry(sidebar, width=18)
search_entry.pack(pady=3)
tk.Button(sidebar, text="Search", command=search, width=15).pack(pady=3)

tk.Label(sidebar, text="Sort by:", font=("Arial", 9)).pack(pady=(10, 3), anchor=tk.W)
sort_combo = ttk.Combobox(sidebar, values=["name", "size", "date"], state="readonly", width=15)
sort_combo.set("name")
sort_combo.pack(pady=3)
tk.Button(sidebar, text="Sort", command=sort_files, width=15).pack(pady=3)

# Right side
right = tk.Frame(main)
right.pack(side=tk.RIGHT, fill=tk.BOTH, expand=True)

# Output
output = tk.Text(right, wrap=tk.WORD)
output.pack(fill=tk.BOTH, expand=True)
output.insert(tk.END, "Welcome to ByteClean")

root.mainloop()
