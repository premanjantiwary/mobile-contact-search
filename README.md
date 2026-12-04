# Mobile Contact Number Search

A menu-driven C console application that stores up to 50 contacts (name and mobile number) in an array of structs and supports insertion, deletion by position, traversal, and linear search.

**Institution:** Uttaranchal Institute of Technology, Uttaranchal University, Dehradun  
**Subject:** Data Structures and Algorithms with C (TCS 200)  
**Submitted by:** Premanjan Tiwary (45), Pyush Kumar (44), Nitin Thapa (41), Paridhi Mishra (42), Payal Bajwa (43)  
**Faculty Coordinator:** Jitender Kumar Gupta

## Features
1. **Add Contact** — Validates non-empty name, 7–15 digit numeric phone number (stored as a string to preserve leading zeroes), capacity limit (`MAX_CONTACTS = 50`), and duplicate rejection.
2. **Delete Contact by Position** — Deletes a 1-based entry and shifts remaining contacts left.
3. **Display All Contacts** — Traverses and prints the contact list in a table.
4. **Search Mobile Number** — Performs linear search (`O(n)`) and prints the matching contact and position.

## Compile and Run
```bash
gcc Mobile_Contact_Number_Search.c -o contact_manager
./contact_manager
```
On Windows:
```powershell
gcc Mobile_Contact_Number_Search.c -o contact_manager.exe
.\contact_manager.exe
```
