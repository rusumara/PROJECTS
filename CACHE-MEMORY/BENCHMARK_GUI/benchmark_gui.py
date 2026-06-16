import tkinter as tk
from tkinter import scrolledtext, font
import subprocess
import platform

EXECUTABLE_NAME = "cache_test"
if platform.system() == "Windows":
    EXECUTABLE_NAME += ".exe"

TESTS = {
    "1. Bandwidth Tests": 1,
    "2. Latency Tests": 2,
    "3. Stride Test": 3,
    "4. Copy Test": 4,
    "5. Matrix Multiplication": 5,
    "6. Prefetch Sensitivity Test": 6,
    "7. TLB Latency Test": 7,
}

def run_test(test_id, test_name):
    output_text.delete(1.0, tk.END)
    output_text.insert(tk.END, f"--- Running Test {test_id}: {test_name} ---\n\n")
    output_text.update() 

    try:
        command = [f"./{EXECUTABLE_NAME}", str(test_id)]
        
        result = subprocess.run(
            command,
            capture_output=True,
            text=True,
            check=True, 
            shell=False,
            cwd='.' 
        )
        
        output_text.insert(tk.END, result.stdout)
        
    except subprocess.CalledProcessError as e:
        output_text.insert(tk.END, f"\n*** EXECUTION ERROR (C program returned non-zero exit code) ***\n")
        output_text.insert(tk.END, f"STDERR:\n{e.stderr}")
    except FileNotFoundError:
        output_text.insert(tk.END, f"\n*** ERROR: Executable '{EXECUTABLE_NAME}' not found! ***\n")
        output_text.insert(tk.END, "Please ensure it is compiled and in the same directory.")
    except Exception as e:
        output_text.insert(tk.END, f"\n*** UNEXPECTED PYTHON ERROR ***\n{e}")


root = tk.Tk()
#root.title("CPU/Memory Microbenchmark GUI")
root.geometry("1000x700")
title = tk.Label(
    root,
    text="🎀 CPU / Memory Microbenchmark 🎀",
    font=("Segoe Script", 16, "bold"),
    fg="#ffcad4",
    bg="#2a0134"
)
title.pack(pady=(10, 0))



button_font = font.Font(family="Comic Sans MS", size=10, weight="bold")

button_frame = tk.Frame(root, padx=10, pady=10, bg="#f0f0f0")
button_frame.pack(side=tk.TOP, fill=tk.X)


for label, test_id in TESTS.items():
    button = tk.Button(
        button_frame, 
        text=f"🎀 {label} 🎀", 
        command=lambda id=test_id, name=label: run_test(id, name), 
        width=18,
        height=2,
        font=button_font,
        bg="#AF4C8E", 
        fg="white", #
        activebackground="#8e45a0"
    )
    button.pack(padx=5, pady=5, side=tk.LEFT)

output_frame = tk.Frame(root, padx=10, pady=10, bg="#cccccc")
output_frame.pack(side=tk.BOTTOM, fill=tk.BOTH, expand=True)

output_text = scrolledtext.ScrolledText(
    output_frame,
    wrap=tk.WORD,
    font=("Comic Sans MS", 10),
    bg="#ffcad4",
    fg="indigo",
    insertbackground="purple" 
)
output_text.pack(fill=tk.BOTH, expand=True)
output_text.insert(tk.END, "GUI Initialized. Compile 'cache_test' and run a benchmark!")

root.mainloop()