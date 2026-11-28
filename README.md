# INVERTED SEARCH

## Project Overview
Inverted Search is a file-based information retrieval system developed using C programming. It implements an inverted indexing technique to efficiently search for keywords across multiple text files.

The application maps each unique word to the list of files in which it appears, along with its frequency of occurrence. It uses a Hash Table and Linked List to organize and retrieve indexed data efficiently.

## Technologies Used
- **Programming Language:** C
- **Data Structures:** Hash Table, Singly Linked List
- **Concepts:** Pointers, Dynamic Memory Allocation, String Manipulation
- **File Handling:** File I/O Operations
- **Platform:** Linux
- **Compiler:** GCC

## Key Features
- **Database Creation:** Creates an inverted index by extracting words from multiple text files.
- **Database Search:** Searches for a keyword and displays the corresponding filenames and word frequencies.
- **Database Display:** Displays the complete inverted index.
- **Database Update:** Updates the existing database using a backup file.
- **Database Save:** Saves the indexed database into a backup file for future use.

## Data Structures
- **Hash Table:** Stores unique words in indexed buckets for efficient searching.
- **Linked List:** Handles hash collisions and maintains file-related information.
- **Dynamic Memory Allocation:** Allocates memory for database nodes and file information at runtime.

## Key Challenges
- Implementing an efficient inverted indexing mechanism.
- Handling hash collisions using linked lists.
- Managing dynamic memory allocation and pointers.
- Maintaining word frequency across multiple files.
- Implementing database backup and update operations.
- Ensuring efficient keyword retrieval.

## Compilation

```bash
gcc *.c 
```

## Execution

```bash
./a.out
```

## Sample Operations

1. Create Database
2. Display Database
3. Search Database
4. Save Database
5. Update Database
6. Exit

## Learning Outcomes
- Practical implementation of Hash Tables and Linked Lists.
- Improved understanding of file handling in C.
- Hands-on experience with dynamic memory allocation.
- Application of data structures in information retrieval systems.
- Improved problem-solving and memory management skills.

## Author

**Monika M V**

Electronics and Communication Engineering Graduate

GitHub: [mvmonika04](https://github.com/mvmonika04)
