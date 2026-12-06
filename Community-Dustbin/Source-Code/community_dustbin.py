
import tkinter as tk
from tkinter import messagebox
import csv
import os
from datetime import datetime

# Household information
households = {
    "HOUSE1": "Pending",
    "HOUSE2": "Pending",
    "HOUSE3": "Pending",
    "HOUSE4": "Pending"
}

CSV_FILE = "household_records.csv"


def update_display():
    for house in households:
        status_labels[house].config(text=households[house])


def save_records():
    with open(CSV_FILE, "w", newline="") as file:
        writer = csv.writer(file)
        writer.writerow(["Household", "Status", "Last Updated"])

        for house in households:
            writer.writerow([
                house,
                households[house],
                datetime.now().strftime("%d-%m-%Y %H:%M:%S")
            ])


def process_scan():
    house = entry.get().strip().upper()

    if house in households:
        households[house] = "Done"

        update_display()
        save_records()

        message_label.config(
            text=house + " successfully recorded!",
            fg="green"
        )

    else:
        message_label.config(
            text="Unknown household ID!",
            fg="red"
        )

    entry.delete(0, tk.END)


def reset_records():
    for house in households:
        households[house] = "Pending"

    update_display()
    save_records()

    message_label.config(
        text="All household records reset.",
        fg="blue"
    )


# Main window
window = tk.Tk()
window.title("Community Dustbin System")
window.geometry("500x450")
window.configure(bg="white")

# Heading
heading = tk.Label(
    window,
    text="COMMUNITY DUSTBIN SYSTEM",
    font=("Arial", 18, "bold"),
    bg="white"
)
heading.pack(pady=20)

# Subtitle
subtitle = tk.Label(
    window,
    text="Household Waste Disposal Tracker",
    font=("Arial", 12),
    bg="white"
)
subtitle.pack(pady=5)

# Household status section
status_frame = tk.Frame(window, bg="white")
status_frame.pack(pady=20)

status_labels = {}

for house in households:
    row = tk.Frame(status_frame, bg="white")
    row.pack(pady=5)

    name = tk.Label(
        row,
        text=house,
        width=15,
        font=("Arial", 12, "bold"),
        bg="white"
    )
    name.pack(side=tk.LEFT)

    status = tk.Label(
        row,
        text=households[house],
        width=15,
        font=("Arial", 12),
        bg="white"
    )
    status.pack(side=tk.LEFT)

    status_labels[house] = status

# Scan simulation section
instruction = tk.Label(
    window,
    text="Enter Household ID to Simulate QR Scanning:",
    bg="white",
    font=("Arial", 11)
)
instruction.pack(pady=10)

entry = tk.Entry(
    window,
    font=("Arial", 13),
    justify="center"
)
entry.pack(pady=5)

scan_button = tk.Button(
    window,
    text="Simulate QR Scan",
    command=process_scan,
    font=("Arial", 11, "bold"),
    bg="lightgreen"
)
scan_button.pack(pady=10)

# Message display
message_label = tk.Label(
    window,
    text="Waiting for household identification...",
    font=("Arial", 11),
    bg="white"
)
message_label.pack(pady=10)

# Reset button
reset_button = tk.Button(
    window,
    text="Reset Weekly Records",
    command=reset_records,
    font=("Arial", 10),
    bg="lightblue"
)
reset_button.pack(pady=10)

# Save initial records
if not os.path.exists(CSV_FILE):
    save_records()

window.mainloop()
