# CampusAssist — Campus Management System

## Requirements
- GCC or another C11-compatible compiler.
- No third-party libraries.

## Build and run
```bash
gcc -std=c11 -O2 -Wall campusassist.c -o campusassist
./campusassist
```
Windows MinGW:
```powershell
gcc -std=c11 -O2 -Wall campusassist.c -o campusassist.exe
.\campusassist.exe
```

## Login
- Administrator: username `admin`, password `1234` (change these constants in `main` before deployment).
- Student: login using the student ID registered by the administrator.

## Features
- Student CRUD, hash-table lookup (open addressing), and reports sorted by name/CGPA.
- Book CRUD, ID/title search, copy tracking, issue/return validation.
- FIFO reservations per book; a returned copy is automatically issued to the earliest valid active reservation.
- Complaint tickets with Critical/High/Medium/Low priorities. Equal priorities are ordered by submission sequence. Students can check their own ticket status.
- Binary persistence files are created in the working directory: `students.dat`, `books.dat`, `loans.dat`, `reservations.dat`, `complaints.dat`, `meta.dat`.

## Important operational notes
- Run the program from the same folder each time so it finds its `.dat` files.
- Back up the `.dat` files before replacing the executable.
- This is an educational single-user console application. The default administrator password is intentionally simple and is not suitable for production.
- The program uses fixed capacities (students 1000, books 1000, loans/reservations/complaints 3000 each). Increase the constants if required.
