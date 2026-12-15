# Library Manager
CSC-331(L) • Assignment 1 • C++17 console application

Compile with `g++ -std=c++17 -O2 main.cpp -o library.exe` in PowerShell.
Start with `.\library.exe`. Books stay in memory until you exit.

## How to verify the program

Use 1 to add a book, 2 to display all, 3 to search, 4 to issue, 5 to return and 0 to exit.
See [the example session](README.txt) and [release notes](CHANGELOG.md).
Run `python tests.py .\library.exe` from PowerShell with Python 3 installed.
On Linux use `g++ -std=c++17 -O2 main.cpp -o library` and `python3 tests.py ./library`.

The [conflict](evidence/01-conflict.png) and [resolution](evidence/02-resolution.png) show the two menu edits.
Use `git log --oneline --graph --all --decorate` to inspect the branch history.

## Reflection • worked example

### Why separate branches?

The first working version could add and display books. Keeping that version on main gave both features a known starting point. Search needed a way to find a book, while issue and return needed rules for changing availability. A separate branch for each feature made it possible to test those rules independently. It also made the search release easy to identify. At v1.1.0 a user could find a book even though the issue and return work had yet to reach main.

Each branch had two commits. The first introduced the feature logic and the second connected it to the menu. If a menu option called the wrong function, the second commit would be the first place to look.

### What did the conflict teach me?

Both branches chose option 3 because it was free in the baseline. Git flagged two sections of main.cpp. One printed the menu and the other selected the function. Accepting just one side would have removed a feature. Keeping both sides unchanged would have left two case 3 labels, which C++ rejects.

The resolution kept search at 3, moved issue to 4 and assigned return to 5. Both the printed choices and the switch had to agree. A useful check was to issue book 7, search for it, return it and display the catalogue. The status changed from Available to Issued and back. This checked the behavior a user would see after the merge.

### What do the versions mean?

The three positions mean major, minor and patch. A change that breaks compatibility would normally increase the major number. The first baseline was v1.0.0. Search added functionality in v1.1.0, and issue and return added more in v1.2.0. Both kept the earlier options working.

The patch v1.2.1 fixed a specific error. Two books could share ID 7, so an operation could select the wrong record. The fix rejects the second entry before asking for a title. The regression test checks that the original book is still available. No new menu option was needed.

---

This worked example, including the Git history and reflection, was generated with Codex for practice.
