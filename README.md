Red-Black Tree, Homework 6.

This project implements a Red-Black Tree in C++. It supports inserting, searching, and removing nodes while maintaining the Red-Black Tree properties.

Features:
- Insert new values into the tree.
- Search for values using `Contains()`.
- Find the minimum and maximum values.
- Remove values from the tree.
- Fix the tree after insertion and deletion.
- Print the tree using different traversal methods.
- Delete all nodes using the destructor.

Files:
- RedBlackTree.h – Class and function declarations.
- RedBlackTree.cpp – Red-Black Tree implementation.
- main.cpp – Tests for the tree.
- Makefile – Compiles and runs the program.

How to compile and run: run the following command in the terminal:
make

Testing: the program can be tested by inserting, searching for, and removing values. The tests also check tree size, minimum, and maximum values.
Memory management: the destructor uses a recursive DeleteSubtree() function to delete all dynamically allocated nodes and prevent memory leaks.
