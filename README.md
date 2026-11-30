# Inverted Search Engine Using C

## 📌 Project Overview

The Inverted Search Engine is a file-based searching application developed using the C programming language. It creates an inverted index of words from multiple text files and allows users to search for a particular word efficiently.

Instead of searching every file repeatedly, the application stores words along with their file names and occurrence counts in a structured database.

## 🎯 Objectives

- Implement an inverted indexing mechanism.
- Search words efficiently across multiple files.
- Store and update word information.
- Understand and implement data structures using C.
- Perform file handling and dynamic memory allocation.

## 🛠️ Technologies Used

- Programming Language: C
- Data Structures: Hash Table, Linked List
- Concepts:
  - Pointers
  - Dynamic Memory Allocation
  - File Handling
  - String Manipulation
  - Hashing
  - Linked Lists

## ⚙️ Features

1. **File Validation**
   - Validate input text files.
   - Avoid duplicate file entries.

2. **Create Database**
   - Read words from multiple text files.
   - Create an inverted index using a hash table.
   - Store each word with its corresponding file count and occurrence details.

3. **Display Database**
   - Display the complete inverted index.

4. **Search Database**
   - Search for a specific word.
   - Display the files containing the word and their occurrence counts.

5. **Update Database**
   - Update the database using additional files.

6. **Save Database**
   - Save the generated database into a file for future use.

## 🗂️ Data Structure

The project uses a hash table containing 27 buckets:

- Buckets 0–25: Alphabetical characters (a–z).
- Bucket 26: Special characters and non-alphabetic characters.

Each word node maintains:
- Word
- File count
- Link to file nodes

Each file node maintains:
- File name
- Word occurrence count
- Link to the next file node

## 🚀 Compilation and Execution

### Compile

```bash
gcc *.c f1.txt f2.txt
```

### Run

```bash
./inverted_search
```

## 📂 Project Operations

- Create Database
- Display Database
- Search Word
- Update Database
- Save Database

## 📚 Learning Outcomes

Through this project, I gained practical experience in:

- Implementing hash tables and linked lists.
- Managing dynamic memory allocation.
- Working with file operations in C.
- Designing efficient searching techniques.
- Understanding inverted indexing concepts.


GitHub: [seshureddy25](https://github.com/seshureddy25)

Project:
