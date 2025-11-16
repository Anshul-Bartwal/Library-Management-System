# Plan for Library Management System

## Phase 1:
- **Goal** : To design and implement a Library Management System in C that manages books, members, and book issue/return records 
- **Features**

    - Add, delete, search, and view books

    - Register new members

    - Issue and return books

    - Maintain availability status of books

    - Save and load data from a file
    

## Phase 2:
- Identify Entities (Structs)
    - Book

    - Member

    - Transaction (for issue/return tracking)

## Phase 3: File strucutre
- Something like this (not final)
```
LibraryManagement/
│
├── include/
│   ├── book.h
│   ├── member.h
│   ├── transaction.h
│
├── src/
│   ├── main.c
│   ├── book.c
│   ├── member.c
│   ├── transaction.c
│
├── data/
│   ├── books.dat
│   ├── members.dat
│   ├── transactions.dat
│
```
## Phase 5: Implpementation

| Step | Task                                       | Description                                                  |
| ---- | ------------------------------------------ | ------------------------------------------------------------ |
| 1    | Create `book.h` and `book.c`               | Functions: `addBook()`, `displayBooks()`, `searchBookById()` |
| 2    | Create `member.h` and `member.c`           | Functions: `addMember()`, `viewMembers()`                    |
| 3    | Create `transaction.h` and `transaction.c` | Functions: `issueBook()`, `returnBook()`                     |
| 4    | Build `main.c`                             | Menu: Books / Members / Transactions / Exit                  |
| 5    | Implement file I/O                         | Use `fopen`, `fprintf`, `fscanf` for saving/loading          |
| 6    | Test each module separately                | Test add/search before linking                               |
| 7    | Combine & Debug                            | Make sure menu navigation works                              |
| 8    | Add small details                          | Input validation, pretty formatting                          |
| 9    | Documentation                              |              |

## Phase 6: Documentation
---