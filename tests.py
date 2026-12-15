"""Run with python tests.py ./library or python tests.py .\\library.exe"""
import subprocess
import sys

def check(label, data, *expected):
    result = subprocess.run([sys.argv[1]], input=data, text=True,
                            capture_output=True, check=True, timeout=4)
    remaining = result.stdout
    for message in expected:
        assert message in remaining, (label, message, result.stdout)
        remaining = remaining.split(message, 1)[1]
    if label == "Exit":
        assert "No books yet." not in result.stdout
    print("PASS", label)

book = "1\n7\nThe Hobbit\nJRR Tolkien\n"
row = "7 | The Hobbit | JRR Tolkien | "
check("Exit", "0\n2\n")
check("Empty list", "2\n0\n", "No books yet.")
check("Add and display", book+"2\n0\n", "Book added.", row+"Available")
check("Search second book", book+"1\n9\nDune\nFrank Herbert\n3\n9\n0\n",
      "9 | Dune | Frank Herbert | Available")
check("Missing IDs", "3\n8\n4\n8\n5\n8\n0\n", *["Book not found."]*3)
check("Issue, search, return and display", book+"4\n7\n3\n7\n5\n7\n2\n0\n",
      "Book issued.", row+"Issued", "Book returned.", row+"Available")
check("Repeated operations", book+"5\n7\n4\n7\n4\n7\n0\n",
      "Already available.", "Book issued.", "Already issued.")
check("Invalid input", "abc\n8\n1\n0\n3\n7x\n0\n",
      "Invalid number.", "Invalid choice.", "ID must be positive.", "Invalid number.")
check("Blank title", "1\n2\n  \nName\n0\n", "Title and author are required.")
check("Duplicate ID", book+"1\n7\n2\n0\n", "Duplicate ID.", row+"Available")
