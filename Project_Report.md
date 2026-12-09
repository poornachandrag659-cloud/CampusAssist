# CampusAssist — Project Report

## 1. Problem statement
CampusAssist integrates student records, library circulation and reservations, facility complaints, and summary reports in one menu-driven C application. It avoids disconnected registers and enforces references between students, books, loans, reservations, and complaints.

## 2. Assumptions and rules
1. Student IDs, book IDs and complaint ticket IDs are unique.
2. Only registered students can use the student portal or submit library/complaint requests.
3. A student may have at most one active loan or active reservation for the same book.
4. A book cannot be removed while copies are issued. Its total cannot be reduced below the number currently issued.
5. When a book is returned, the earliest active reservation for that book belonging to a currently registered student is automatically issued the copy.
6. Complaint priorities are Critical=4, High=3, Medium=2, Low=1. Equal priorities are processed in submission order. Status is Pending, In progress, or Resolved.
7. Records are stored as binary files in the current working directory.

## 3. Data structures and justification
| Entity / operation | Representation | Reason |
|---|---|---|
| Students | Fixed array + open-addressed hash table | Compact records; average O(1) ID lookup |
| Books | Array | Simple catalog traversal and updates; O(B) title search |
| Loans | Array of active/inactive records | Directly links student ID and book ID; easy return validation |
| Reservations | Array with monotonically increasing sequence | FIFO ordering by sequence; O(R) selection |
| Complaints | Array with priority and sequence | Stable priority ordering; easy sorting for display |
| Sorted reports | Temporary array + `qsort` | Does not disturb stored order |

Hash collisions use linear probing. The table is rebuilt after student add/remove and after loading saved records.

## 4. Algorithms / pseudocode

### Student lookup
```
h = student_id mod HASH_SIZE
while slot h is occupied:
    if stored student ID equals requested ID: return record
    h = (h + 1) mod HASH_SIZE
return NOT_FOUND
```

### Issue a book
```
verify student exists and book exists
reject if student already has this book
if available copies == 0:
    append active reservation with next sequence number
else:
    decrement available copies
    append active loan(student_id, book_id)
save all records
```

### Return and reservation processing
```
find active loan matching student and book
mark loan inactive; increment available copies
find active valid reservation for book with smallest sequence
if found:
    mark reservation inactive
    decrement available copies
    create loan for waiting student
save all records
```

### Complaint ordering
```
collect unresolved complaint indexes
sort by priority descending, then sequence ascending
display in that order
```

## 5. Complexity analysis
Let S=students, B=books, L=loan records, R=reservation records, C=complaints.
| Operation | Time | Extra space |
|---|---:|---:|
| Student lookup | Average O(1), worst O(S) | O(1) |
| Student insert/delete | O(S) rebuild hash | O(1) |
| Book ID search | O(B) | O(1) |
| Book title search | O(B) | O(1) |
| Issue / return | O(L + R) worst case | O(1) |
| Reservation enqueue | O(1) | O(1) |
| Find next reservation | O(R) | O(1) |
| Complaint display in priority order | O(C²) simple in-place index sort | O(C) |
| Student sorting | O(S log S) | O(S) |
| Persistence save/load | O(S+B+L+R+C) | O(1) streaming |

## 6. Testing checklist
- Register a student, then log in with that ID.
- Try duplicate student IDs and invalid CGPA values.
- Add a book with one copy; issue it; verify available count becomes zero.
- Attempt another issue; verify a reservation is created instead of negative availability.
- Return the first copy; verify it is automatically issued to the waiting student.
- Try returning a book without an active loan.
- Submit complaints at different priorities and verify priority order and FIFO tie-breaking.
- Update a ticket through Pending → In progress → Resolved; verify student status view.
- Exit and restart; verify records persist.

## 7. Comparative performance study
The following is a reproducible benchmark plan. Run the application with generated datasets at increasing sizes and measure:
- Hash lookup: time 10,000 successful and unsuccessful ID lookups.
- Linear book search: time 10,000 ID/title searches.
- Sorting: time `qsort` for student arrays of 100, 500, and 1,000 records.
Use `clock()` from `<time.h>` and report average microseconds per operation. Expected trends: hash lookup is approximately constant at a controlled load factor but degrades with collisions; array book search grows linearly; sorting grows approximately with n log n. Record actual machine/compiler details and measured values during demonstration; do not present theoretical estimates as measured results.

## 8. Limitations and future improvements
Fixed-size arrays limit capacity; binary files are compiler/structure-layout dependent; authentication is basic; title search is linear; complaint ordering is sorted when displayed rather than maintained in a heap. Production improvements include dynamic allocation, password hashing/roles, input validation, database transactions, audit logs, and a binary heap for complaint scheduling.

## 9. Conclusion
CampusAssist demonstrates integrated use of hashing, arrays, FIFO sequence-based reservation handling, stable priority ordering, sorting, and file persistence in a single C application.
