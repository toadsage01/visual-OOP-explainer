import os
import json
from datetime import datetime, timedelta
import re

# --- CONFIGURATION ---
# 1. SET THIS to the full path of your notes folder.
#   For Windows: "C:\\Users\\YourUser\\Documents\\Notes"
#   For macOS/Linux: "/Users/YourUser/Documents/Notes"
NOTES_FOLDER = "C:\\Users\\91620\\Desktop\\CODE\\REVISION DAILY" 

# 2. This is the file that will store your revision history. It will be created automatically.
TRACKER_FILE = "revision_tracker.json"

# 3. These are the revision intervals in days. # Customize as needed.
REVISION_INTERVALS = [1, 3, 7, 15, 30, 60, 120, 240]


def load_revision_tracker(filepath):
    """Loads the revision history from the JSON file."""
    try:
        with open(filepath, 'r') as f:
            return json.load(f)
    except FileNotFoundError:
        # Start with an empty history.
        return {}

def save_revision_tracker(filepath, data):
    """Saves the updated revision history to the JSON file."""
    with open(filepath, 'w') as f:
        # indent=4 makes the JSON file human-readable.
        json.dump(data, f, indent=4)

def run_reminder_check():
    """Main function to check for files that need revision today."""
    
    tracker = load_revision_tracker(TRACKER_FILE)
    today = datetime.now().date()
    reminders_for_today = []

    print(f"Checking for revisions due on: {today.strftime('%d-%b-%Y')}")

    try:
        filenames = os.listdir(NOTES_FOLDER)
    except FileNotFoundError:
        print(f"\nERROR: The folder '{NOTES_FOLDER}' was not found.")
        return

    for filename in filenames:
        if not filename.endswith('.txt'):
            continue

        try:
            match = re.search(r'(\d{1,2}-\d{1,2}-\d{4})', filename)
            if match:
                date_part = match.group(1)
                original_date = datetime.strptime(date_part, '%d-%m-%Y').date()
            else:
                print(f"  - Skipping '{filename}' (no valid date found).")
                continue

        except (IndexError, ValueError):
            print(f"  - Skipping '{filename}' (improperly named).")
            continue

        for days in REVISION_INTERVALS:
            revision_date = original_date + timedelta(days=days)

            if revision_date == today:
                completed_revisions = tracker.get(filename, [])
            
                # Check if this revision has NOT been done. If so, add to list for display.
                # The tracker is no longer updated here.
                if revision_date.isoformat() not in completed_revisions:
                    if filename not in reminders_for_today:
                        reminders_for_today.append(filename)

    # The output and saving logic.
    print("\n--- Revision Reminder ---")
    if reminders_for_today:
        print("🔔 The following files are due for revision today:\n")
        for item in reminders_for_today:
            print(f"  - {item}")
        
        print("-" * 25)
        confirm = input("Mark these as completed for today? (yes/no): ").lower()
        print("-" * 25)

        if confirm == 'yes':
            # If confirmed, now we update the tracker for each file
            for filename in reminders_for_today:
                if filename not in tracker:
                    tracker[filename] = []
                # Add today's date to mark this revision as complete
                tracker[filename].append(today.isoformat())
            
            save_revision_tracker(TRACKER_FILE, tracker)
            print("✅ Great! Your revision tracker has been updated.")
        else:
            print("Okay, tracker not updated. These reminders will appear next time you run the script.")
            
    else:
        print("✅ No new revisions due today. Great job!")

# This makes the script run when you execute it from the command line.
if __name__ == "__main__":
    run_reminder_check()