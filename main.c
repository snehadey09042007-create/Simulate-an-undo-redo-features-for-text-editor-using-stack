# CHAPTER 1: INTRODUCTION 
# 1.1 Background 
Whenever we type something in Notepad, MS Word, or any code editor, we often make spelling mistakes or accidentally delete a line we actually needed. In those moments, pressing Ctrl + Z (Undo) brings our previous text back right away, and Ctrl + Y (Redo) restores what we just undid. Behind the scenes, this everyday feature works using a fundamental Data Structure called a Stack. Since a stack follows the Last-In, First-Out (LIFO) rule, the most recent change made by the user is always the first one to be reversed. 
# 1.2 Problem Statement 
If a text editor does not have an Undo or Redo mechanism, fixing mistakes becomes frustrating for the user. Without state tracking: 
- Time consumption: The user has to manually retype deleted sentences or delete wrong words character by character. 
- Human error: While retyping lost content from memory, users easily make new typing mistakes. 
- Storage wastage: Saving separate backup files after every minor edit wastes disk space and becomes difficult to organize. 
# 1.3 Objectives 
- To understand how the LIFO property of a Stack applies to real-world software features like Undo and Redo. 
- To implement a custom Stack data structure from scratch in C using structures (struct) and character arrays. 
- To build a menu-driven text editor simulation that supports writing text, undoing changes, redoing changes, and viewing the current document. 
- To ensure both stack overflow and stack underflow conditions are handled safely without crashing the program. 
-To document the working logic, test cases, and future improvements clearly in this report. 
# CHAPTER 2: PROJECT PLANNING AND PROBLEM 

 
