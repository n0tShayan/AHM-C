"""
AHM-C compiler - graphical front end.

A simple Tkinter window: write or open a C program on the left, press
Compile, and every phase of the compiler shows up in its own tab.
It just calls ahmc.exe with --all and splits the output by phase.

Run:  python gui/ahmc_gui.py
"""
import os
import subprocess
import sys
import tempfile
import tkinter as tk
from tkinter import filedialog, ttk

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
COMPILER = os.path.join(ROOT, "ahmc.exe" if os.name == "nt" else "ahmc")

TABS = [
    ("Tokens", "PHASE 1"),
    ("Syntax Tree", "PHASE 2"),
    ("Symbol Table", "PHASE 3"),
    ("Intermediate Code", "PHASE 4"),
    ("Optimized Code", "PHASE 5"),
    ("Assembly", "PHASE 6"),
    ("Program Output", "PROGRAM OUTPUT"),
]

SAMPLE = """#include <stdio.h>

int factorial(int n)
{
    if (n <= 1)
        return 1;
    return n * factorial(n - 1);
}

int main()
{
    int i;
    for (i = 1; i <= 5; i++)
        printf("%d! = %d\\n", i, factorial(i));
    return 0;
}
"""


def split_phases(output):
    """Cuts the compiler output into pieces using the ==== PHASE ==== lines."""
    parts = {}
    current = "messages"
    parts[current] = []
    for line in output.splitlines():
        if line.startswith("====================") and line.endswith("===================="):
            current = line.strip("= ").strip()
            parts[current] = []
        else:
            parts[current].append(line)
    return {k: "\n".join(v).strip("\n") for k, v in parts.items()}


class App:
    def __init__(self, root):
        self.root = root
        self.path = None
        root.title("AHM-C Compiler")
        root.geometry("1250x750")

        bar = tk.Frame(root, pady=4)
        bar.pack(fill="x")
        tk.Button(bar, text="Open", width=10, command=self.open_file).pack(side="left", padx=4)
        tk.Button(bar, text="Save", width=10, command=self.save_file).pack(side="left", padx=4)
        tk.Button(bar, text="Compile", width=10, command=self.compile).pack(side="left", padx=4)
        tk.Button(bar, text="Compile + Run", width=14, command=lambda: self.compile(run=True)).pack(side="left", padx=4)
        self.no_opt = tk.BooleanVar(value=False)
        tk.Checkbutton(bar, text="turn off optimizer", variable=self.no_opt).pack(side="left", padx=10)
        self.file_label = tk.Label(bar, text="(new file)", fg="gray")
        self.file_label.pack(side="right", padx=8)

        panes = tk.PanedWindow(root, orient="horizontal", sashwidth=6)
        panes.pack(fill="both", expand=True)

        left = tk.Frame(panes)
        tk.Label(left, text="Source code", anchor="w").pack(fill="x")
        self.editor = tk.Text(left, font=("Consolas", 11), undo=True, wrap="none")
        self.editor.pack(fill="both", expand=True)
        self.editor.insert("1.0", SAMPLE)
        panes.add(left, width=520)

        right = tk.Frame(panes)
        self.tabs = ttk.Notebook(right)
        self.tabs.pack(fill="both", expand=True)
        self.views = {}
        for title, _ in TABS:
            frame = tk.Frame(self.tabs)
            text = tk.Text(frame, font=("Consolas", 10), wrap="none")
            scroll = tk.Scrollbar(frame, command=text.yview)
            text.configure(yscrollcommand=scroll.set)
            scroll.pack(side="right", fill="y")
            text.pack(fill="both", expand=True)
            self.tabs.add(frame, text=title)
            self.views[title] = text
        panes.add(right)

        tk.Label(root, text="Messages", anchor="w").pack(fill="x")
        self.messages = tk.Text(root, height=7, font=("Consolas", 10), fg="#333")
        self.messages.pack(fill="x")

    def open_file(self):
        path = filedialog.askopenfilename(filetypes=[("C files", "*.c"), ("All files", "*.*")],
                                          initialdir=os.path.join(ROOT, "tests"))
        if not path:
            return
        with open(path, encoding="utf-8") as f:
            self.editor.delete("1.0", "end")
            self.editor.insert("1.0", f.read())
        self.path = path
        self.file_label.config(text=path)

    def save_file(self):
        if not self.path:
            self.path = filedialog.asksaveasfilename(defaultextension=".c",
                                                     filetypes=[("C files", "*.c")])
            if not self.path:
                return
        with open(self.path, "w", encoding="utf-8") as f:
            f.write(self.editor.get("1.0", "end-1c"))
        self.file_label.config(text=self.path)

    def set_text(self, widget, text):
        widget.config(state="normal")
        widget.delete("1.0", "end")
        widget.insert("1.0", text)

    def compile(self, run=False):
        if not os.path.exists(COMPILER):
            self.set_text(self.messages, "Compiler not found at " + COMPILER + "\nRun build.bat first.")
            return

        # the compiler works on a file, so write the editor text to a temp file
        work = tempfile.mkdtemp(prefix="ahmc_")
        src = os.path.join(work, "program.c")
        with open(src, "w", encoding="utf-8") as f:
            f.write(self.editor.get("1.0", "end-1c"))

        args = [COMPILER, "program.c", "--all"]
        if self.no_opt.get():
            args.append("--no-opt")
        if run:
            args.append("--run")
        result = subprocess.run(args, capture_output=True, text=True, cwd=work)
        parts = split_phases(result.stdout + result.stderr)

        for title, key in TABS:
            found = ""
            for name, text in parts.items():
                if name.startswith(key):
                    found = text
            self.set_text(self.views[title], found)

        # errors, warnings and the final status can be printed in any phase
        keep = ("error", "Warning", "Compiled", "Compilation", "No semantic errors")
        lines = [line for line in (result.stdout + result.stderr).splitlines()
                 if any(word in line for word in keep)]
        self.set_text(self.messages, "\n".join(lines))

        # jump to the most useful tab
        if result.returncode != 0:
            self.tabs.select(0)
        elif run:
            self.tabs.select(len(TABS) - 1)
        else:
            self.tabs.select(3)


if __name__ == "__main__":
    root = tk.Tk()
    App(root)
    root.mainloop()
