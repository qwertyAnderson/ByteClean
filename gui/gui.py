import os
import ctypes
import tkinter as tk
from tkinter import filedialog, ttk


# ENSURE WORKING DIRECTORY IS PROJECT ROOT
project_root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(project_root)

# DLL LOADING 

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


# COLOR PALETTE 

BG_DARK = "#00393c"
BG_DARK_ALT = "#073238"
BG_TEAL = "#0f5659"
ACCENT_PINK = "#e40178"
LIGHT_BG = "#f3f3f3"
WHITE = "#ffffff"
TEXT_DARK = "#1a1a1a"
TEXT_LIGHT = "#666666"
BORDER_LIGHT = "#e0e0e0"


#  ROOT WINDOW 

root = tk.Tk()
root.title("ByteClean" )
root.geometry( "1400x800")
root.configure(bg=BG_DARK)
root.resizable(True, True )
root.option_add(
    "*TCombobox*Listbox.font",
    ( "Segoe UI", 14, "bold")
)

# MAIN LAYOUT

main_container = tk.Frame(root, bg=BG_DARK)
main_container.pack(fill="both", expand=True)
main_container.grid_columnconfigure(1, weight=1)
main_container.grid_rowconfigure(0, weight=1)


# SIDEBAR 

sidebar = tk.Frame(main_container, bg=BG_DARK_ALT, width=300)
sidebar.grid(row=0, column=0, sticky="ns", padx=0, pady=0)
sidebar.pack_propagate(False)
sidebar.grid_propagate(False)


# RIGHT PANEL

right_container = tk.Frame(main_container, bg=LIGHT_BG)
right_container.grid(row=0, column=1, sticky="nsew", padx=20, pady=20)


#SIDEBAR: TITLE & LOGO 

title_frame = tk.Frame(sidebar, bg=BG_DARK_ALT)
title_frame.pack(fill="x", padx=20, pady=(8, 8))

title_icon = tk.Label(
    title_frame,
    text="📁",
    font=("Segoe UI", 22),
    bg=BG_DARK_ALT,
    fg=WHITE
)
title_icon.pack(anchor="w", pady=(0, 2))

title = tk.Label(
    title_frame,
    text="ByteClean",
    font=("Segoe UI", 18, "bold"),
    fg=WHITE,
    bg=BG_DARK_ALT
)
title.pack(anchor="w", padx=0)

subtitle = tk.Label(
    title_frame,
    text="Smart File Manager",
    font=("Segoe UI", 9),
    fg="#a8c5c8",
    bg=BG_DARK_ALT
)
subtitle.pack(anchor="w", pady=(1, 0))


#  DIVIDER 

divider1 = tk.Frame(sidebar, bg=BG_TEAL, height=1)
divider1.pack(fill="x", padx=15, pady=(6, 10))


# OUTPUT HELPER

def show_output(text):
    output_text.config(state=tk.NORMAL)
    output_text.delete("1.0", tk.END)
    output_text.insert(tk.END, text)
    output_text.config(state=tk.DISABLED)


#  BACKEND FUNCTIONS 

def load_files():
    if not lib:
        show_output("ERROR: DLL not loaded")
        return

    folder = filedialog.askdirectory()
    if folder:
        try:
            lib.load_files(folder.encode("utf-8"))
            # Verify files.txt was created
            if os.path.exists("data/files.txt"):
                with open("data/files.txt", "r") as f:
                    lines = len(f.readlines())
                show_output(f"✅ Loaded folder:\n\n{folder}\n\n📊 Files indexed: {lines}")
            else:
                show_output(f"⚠️ Folder loaded but no files found:\n\n{folder}")
        except Exception as e:
            show_output(f"❌ Error: {str(e)}")
    else:
        show_output("❌ No folder selected")


def display_files():
    if not lib:
        show_output("ERROR: DLL not loaded")
        return

    result = lib.display_files()
    output_text_content = result.decode("utf-8") if result else "No files loaded yet"
    show_output(output_text_content)


def find_duplicates():
    if not lib:
        show_output("ERROR: DLL not loaded")
        return

    result = lib.find_duplicates()
    output_text_content = result.decode("utf-8") if result else "No duplicate files found"
    show_output(output_text_content)


def search():
    if not lib:
        show_output("ERROR: DLL not loaded")
        return

    keyword = search_entry.get().strip()
    if not keyword:
        show_output(" Please enter a keyword to search.")
        return

    result = lib.search_files(keyword.encode("utf-8"))
    output_text_content = result.decode("utf-8") if result else f"No files matching '{keyword}' found"
    show_output(output_text_content)


def sort_files():
    if not lib:
        show_output("ERROR: DLL not loaded")
        return

    selected = sort_combo.get()
    result = lib.sort_files(selected.encode("utf-8"))
    output_text_content = result.decode("utf-8") if result else "No data to sort"
    show_output(output_text_content)


# MODERN BUTTON CREATOR 

def create_modern_button(parent, text, command, icon=""):
    """Create a modern card-style button with teal background."""
    
    # Container frame for button with rounded effect
    btn_frame = tk.Frame(parent, bg=BG_DARK_ALT, highlightthickness=0)
    btn_frame.pack(fill="x", padx=15, pady=7)
    
    # Inner frame for padding effect (simulates rounded corners)
    btn_inner = tk.Frame(btn_frame, bg=BG_TEAL, highlightthickness=0)
    btn_inner.pack(fill="x", padx=2, pady=2)
    
    # Button with styling
    btn = tk.Button(
        btn_inner,
        text=f"{icon} {text}" if icon else text,
        command=command,
        font=("Segoe UI", 13, "bold"),
        bg=BG_TEAL,
        fg=WHITE,
        activebackground=ACCENT_PINK,
        activeforeground=WHITE,
        relief="flat",
        bd=0,
        padx=20,
        pady=16,
        cursor="hand2",
        highlightthickness=0
    )
    btn.pack(fill="x")
    
    # Hover effects - use lighter teal on hover
    def on_enter(e):
        btn.config(bg="#1a8a8f")
        btn_inner.config(bg="#1a8a8f")
    
    def on_leave(e):
        btn.config(bg=BG_TEAL)
        btn_inner.config(bg=BG_TEAL)
    
    btn.bind("<Enter>", on_enter)
    btn.bind("<Leave>", on_leave)
    
    return btn


#  MAIN BUTTONS SECTION 

buttons_section = tk.Frame(sidebar, bg=BG_DARK_ALT)
buttons_section.pack(fill="x", padx=0, pady=(0, 10))

create_modern_button(buttons_section, "Load Files", load_files )
create_modern_button(buttons_section, "Display Files", display_files)
create_modern_button(buttons_section, "Find Duplicates", find_duplicates)


# DIVIDER 

divider2 = tk.Frame(sidebar, bg=BG_TEAL, height=1)
divider2.pack(fill="x", padx=15, pady=(10, 10))


#  SEARCH SECTION 

search_label = tk.Label(
    sidebar,
    text=" SEARCH FILES",
    font=("Segoe UI", 12, "bold"),
    fg="#7dd4d8",
    bg=BG_DARK_ALT
)
search_label.pack(anchor="w", padx=20, pady=(0, 8))

search_entry = tk.Entry(
    sidebar,
    font=("Segoe UI", 12),
    bg=WHITE,
    fg=TEXT_DARK,
    relief="flat",
    bd=0,
    insertbackground=BG_TEAL,
    width=28
)
search_entry.pack(fill="x", padx=20, ipady=12)

create_modern_button(sidebar, "Search", search)


#  DIVIDER 

divider3 = tk.Frame(sidebar, bg=BG_TEAL, height=1)
divider3.pack(fill="x", padx=15, pady=(10, 10))


#  SORT SECTION 

sort_section = tk.Frame(sidebar, bg=BG_DARK_ALT)
sort_section.pack(fill="x", padx=0, pady=(0, 0))

sort_label = tk.Label(
    sort_section,
    text=" SORT FILES",
    font=("Segoe UI", 12, "bold"),
    fg="#7dd4d8",
    bg=BG_DARK_ALT
)
sort_label.pack(anchor="w", padx=20, pady=(5, 8))

# Style combobox
style = ttk.Style()
style.theme_use("clam")

style.configure(
    "Teal.TCombobox",
    fieldbackground=WHITE,
    background=WHITE,
    foreground=TEXT_DARK,
    arrowcolor=BG_TEAL,
    borderwidth=1,
    bordercolor=BG_TEAL,
    padding=10
)

style.map(
    "Teal.TCombobox",
    fieldbackground=[("focus", WHITE)],
    background=[("focus", WHITE)],
    foreground=[("focus", TEXT_DARK)],
    bordercolor=[("focus", BG_TEAL)]
)

sort_combo = ttk.Combobox(
    sort_section,
    values=["name", "size", "date"],
    state="readonly",
    font=("Segoe UI", 18, "bold"),
    style="Teal.TCombobox",
    width=18
)
sort_combo.set("name")
sort_combo.pack(fill="x", padx=10, ipady=8, pady=(0, 8))

create_modern_button(sort_section, "Sort Files", sort_files)

# Vacant space matching dropdown height
vacant_space = tk.Frame(sort_section, bg=BG_DARK_ALT, height=56)
vacant_space.pack(fill="x", padx=0, pady=(8, 0))


#  OUTPUT SECTION 

# Header with title and icon
output_header = tk.Frame(right_container, bg=LIGHT_BG)
output_header.pack(fill="x", pady=(0, 15))

output_icon = tk.Label(
    output_header,
    text="📄",
    font=("Segoe UI", 24),
    bg=LIGHT_BG,
    fg=BG_TEAL
)
output_icon.pack(side="left", padx=(0, 12))

output_title = tk.Label(
    output_header,
    text="Output",
    font=("Segoe UI", 22, "bold"),
    bg=LIGHT_BG,
    fg=TEXT_DARK
)
output_title.pack(side="left", anchor="w")


# Output container with card-style
output_card = tk.Frame(
    right_container,
    bg=WHITE,
    relief="flat",
    bd=0,
    highlightthickness=1,
    highlightbackground=BORDER_LIGHT
)
output_card.pack(fill="both", expand=True)


# Padding frame inside card
output_inner = tk.Frame(output_card, bg=WHITE)
output_inner.pack(fill="both", expand=True, padx=20, pady=20)


# Text widget with modern styling
output_text = tk.Text(
    output_inner,
    wrap="word",
    font=("Segoe UI", 11),
    bg=WHITE,
    fg=TEXT_DARK,
    relief="flat",
    bd=0,
    padx=5,
    pady=5,
    insertbackground=BG_TEAL,
    selectbackground=BG_TEAL,
    selectforeground=WHITE,
    state=tk.DISABLED
)
output_text.pack(fill="both", expand=True)

output_text.insert("1.0", "Welcome to ByteClean\n\nUse the buttons on the left to:\n• Load Files - Select a folder to analyze\n• Display Files - View all loaded files\n• Find Duplicates - Detect duplicate files\n• Search Files - Find files by name\n• Sort Files - Organize files by name, size, or date")


# MAINLOOP 

root.mainloop()