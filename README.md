# Inverted Search – Text Indexing Using Hash Algorithms

This project implements an Inverted Search system developed using the C programming language. The application creates an indexed database of words from multiple text files and enables fast searching of words along with their occurrences and file locations.

The project demonstrates concepts of data structures, hashing techniques, file handling, and efficient searching mechanisms similar to search engine indexing.

The system reads multiple input files, tokenizes words, stores them in a hash table–based indexing structure, and allows users to search words efficiently without scanning entire files repeatedly.

Features:
- Creation of inverted index from multiple text files
- Word tokenization and parsing
- Hash table based indexing
- Fast word search functionality
- Displays file names and occurrence count
- Supports multiple file inputs
- Efficient lookup mechanism
- File handling and dynamic memory management

Technologies Used:
- C Programming Language
- Data Structures and Algorithms
- Hash Tables
- File I/O Operations
- Dynamic Memory Allocation
- GCC Compiler
- Linux Environment

Project Structure:
inverted_search/
main.c  
create_db.c  
search.c  
display.c  
update.c  
header.h  
README.md  

Compilation:
gcc *.c -o inverted_search

Execution:
./inverted_search

Working Principle:
The program reads input text files and extracts individual words. Each word is hashed into a specific index location using a hashing function. The inverted index stores references to files where each word appears along with occurrence frequency. During search operations, the program directly accesses the hashed index, enabling faster retrieval compared to sequential searching.

Learning Outcomes:
- Implementation of hashing techniques
- Understanding inverted indexing concepts
- Efficient searching algorithms
- File processing in C
- Dynamic memory handling
- Data structure design and optimization

Future Improvements:
- Case-insensitive searching
- Stop-word filtering
- GUI-based search interface
- Persistent database storage
- Large dataset optimization

Author:
Aswathi E P  
Embedded Systems Engineer  
Email: aswathigopinath20@gmail.com  
LinkedIn: https://www.linkedin.com/in/aswathi-ep-by0256  
GitHub: https://github.com/aswathi-gopinath  

License:
This project is developed for educational and learning purposes.

