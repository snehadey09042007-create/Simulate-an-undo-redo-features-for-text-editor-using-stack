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
- To document the working logic, test cases, and future improvements clearly in this report. 

# CHAPTER 2: PROJECT PLANNING AND PROBLEM ANALYSIS 

# 2.1 Initial Team Meeting 
In our first group discussion, we decided to build a practical Data Structures and Algorithms (DSA) project using C programming rather than relying on built-in libraries. We chose "Simulation of Undo-Redo Feature for a Text Editor Using Stack" because we use this feature daily, and writing the stack operations (push, pop, isEmpty, isFull) ourselves in C helps us apply what we learned in our DSA classes. We planned a 2-week schedule covering logic design, coding, testing, and report writing. 

# 2.2 Brainstorming and Requirement Identification 
We initially considered using a single 2D character array with manual index tracking to store previous text versions. However, shifting indices manually whenever a user undoes and re-types text gets messy. Defining a dedicated Stack structure in C makes the logic clean because we only ever interact with the top index. 
- Functional Requirements: 

	1. Option to write or append new text to the existing document. 

	2. Option to Undo the last text addition. 

	3. Option to Redo an action that was just undone. 

	4. Option to display the current text on the screen. 

- Non-Functional Requirements: 

	1. Fast execution (O(1) time complexity for push and pop). 

	2. Proper warning messages for Stack Underflow (empty stack) and Stack Overflow (full stack). 

	3. Clean, readable terminal menu so anyone can test it easily. 

# 2.3 Proposed Solution 
Our solution uses two custom stacks (undoStack and redoStack) declared using a struct Stack in C, along with a global character array currentText that holds what is currently visible on the screen: 
1. undoStack: Whenever the user adds new text, we first copy the existing currentText onto undoStack using push() before concatenating the new text. 
2. redoStack: Whenever the user performs an Undo, we push() the currentText onto redoStack and pop() the top string from undoStack to restore the previous state. 
Also, if the user performs an Undo and then writes something brand new, we reset redoStack.top = -1 (clearing the redo history) so old undone states do not mix with the new edits. 

# 2.4 Project Schedule and Task Allocation		
| Task / Activity | Assigned Member(s) | Planned Timeline | Status |
| :--- | :--- | :--- | :--- |
| Requirement analysis | Sneha Dey | Nov 22 – Nov 23, 2026 | Completed |
| System design | Sneha Dey | Nov 24 – Nov 25, 2026 | Completed |
| Development | Sneha Dey | Nov 26 – Nov 27, 2026 | Completed |
| Testing | Sneha Dey | Nov 28, 2026 | Completed |
| Documentation | Sneha Dey | Nov 29, 2026 | Completed |

# CHAPTER 3: REQUIREMENT ANALYSIS AND FEASIBILITY STUDY 
## Hardware and Software Requirements

| Category | Requirement / Specification |
| :--- | :--- |
| *Processor* | Intel Core i3 (8th Gen) / AMD Ryzen 3 or above |
| *RAM* | 4 GB minimum (8 GB used during development) |
| *Storage* | 200 MB free space for compiler and source files |
| *Operating System* | Windows 10 / Windows 11 (64-bit) |
| *Programming Language(s)* | C (ANSI C / C99 Standard) |
| *Frameworks / Libraries* | Standard C Libraries (<stdio.h>, <stdlib.h>, <string.h>) |
| *Database* | Not required (States are stored temporarily in RAM using arrays/structs) |
| *Development Tools* | Visual Studio Code (VS Code) / Code::Blocks, MinGW GCC Compiler |

# CHAPTER 4: SYSTEM DESIGN AND MODELLING
# 4.1 System Architecture
The program is structured into three logical layers inside a C console application:
1. User Interface (main Menu): Reads integer choices (1 to 5) and string inputs using scanf() and fgets(), and prints the current text buffer after every operation.
2. Editor Control Functions (writeText, undo, redo): Controls the movement of text strings between the active buffer and the two stacks.
3. Custom Stack Engine (struct Stack, push, pop): Manages a 2D character array items[MAX][TEXT_SIZE] and an integer top pointer for both undoStack and redoStack.


### Figure 4.1: System Architecture of Undo-Redo Text Editor

```text
[1. Presentation Layer]
         +-------------------------------------------------------+

         |            User Interface (Console CLI)               |
         |        Menu Choices (1-5) & Text Input/Output         |
         +-------------------------------------------------------+
                         |                       ^
              Commands / |                       | Updated Text /
              Text Input |                       | Warnings
                         v                       |
  [2. Control & Logic Layer]
         +-------------------------------------------------------+

         |          Editor Controller Functions (C)              |
         |      writeText() | undo() | redo() | showText()       |
         +-------------------------------------------------------+
                    ^                ^                ^

                    |                |                |
        push()/pop()|    strcpy()/   |    push()/pop()|

                    |    strcat()    |                |
                    v                v                v
  [3. Data Storage Layer (In-Memory / RAM)]
  +---------------------------------------------------------------------+

  |  +-------------------+  +-------------------+  +-----------------+  |
  |  |     undoStack     |  | currentText[SIZE] |  |    redoStack    |  |
  |  |                   |  |                   |  |                 |  |
  |  | struct Stack(LIFO)|  | Active Char Buffer|  |struct Stack(LIFO|  |
  |  | Previous States   |  | Live Doc State    |  | Undone States   |  |
  |  +-------------------+  +-------------------+  +-----------------+  |
  +---------------------------------------------------------------------+
```

# 4.2 Data Flow Diagram (DFD) & Flowchart
Level 0 (Context Flow): The User passes commands (Write, Undo, Redo, Display) to the Text Editor System, and the system outputs either the updated document text or a stack warning message.

* Operation Flow:
* Write: Copy currentText to undoStack--> Reset redoStack.top=1--> Concatenate new string to currentText using strcat().
* Undo: Check undoStack.top == -1. If True, print warning. If False, push(redoStack, currentText) -->pop(undoStack, currentText).
* Redo: Check redoStack.top == -1. If True, print warning. If False, push(undoStack, currentText) --> pop(redoStack, currentText).
## 4.2 Control Flowchart

### Figure 4.2: Control Flowchart for Undo-Redo Text Editor

```text
                        +-----------------------+

                        |         START         |
                        +-----------------------+
                                    |
                                    v
            +-----------------------------------------------+

            | Initialize undoStack, redoStack (top = -1)    |
            | & currentText = ""                            |
            +-----------------------------------------------+
                                    |
                                    v
        +-------------------------------------------------------+

        | Display Menu & Read Choice                            |  <---+
        | (1: Write, 2: Undo, 3: Redo, 4: Display, 5: Exit)     |      |
        +-------------------------------------------------------+      |

                                    |                                  |
                                    v                                  |
                        /-----------------------\                      |
                       /    Select Operation     \                     |
                       \    (1 / 2 / 3 / 4 / 5)  /                     |
                        \-----------------------/                      |
      +-------------+-------+-------+-------+-------------+            |

      |             |               |       |             |            |
  [1. Write]    [2. Undo]       [3. Redo] [4. Display] [5. Exit]       |

      |             |               |       |             |            |
      v             v               v       |             v            |
+-----------+ +-----------+ +-----------+   |        +---------+       |

|Read       | |Is undo    | |Is redo    |   |        |  STOP   |       |
|newText    | |Stack Empty| |Stack Empty|   |        +---------+       |

+-----------+ +-----------+ +-----------+   |                          |

      |         |       |     |       |     |                          |
      v       [Yes]   [No]  [Yes]   [No]    |                          |
+-----------+   |       |     |       |     |                          |

|Empty or   |   v       v     v       v     |                          |
|Limit Full?| +---+   +---+ +---+   +---+   |                          |
+-----------+ |Msg|   |Psh| |Msg|   |Psh|   |                          |

  |       |   |No |   |Red| |No |   |Und|   |                          |
[Yes]   [No]  |Und|   |Pop| |Red|   |Pop|   |                          |

  |       |   +---+   |Und| +---+   |Red|   |                          |
  |       v     |     +---+   |     +---+   |                          |
  |    +-----+  |       |     |       |     |                          |
  |    |Push |  |       |     |       |     |                          |
  |    |Undo,|  |       |     |       |     |                          |
  |    |Clear|  |       |     |       |     |                          |
  |    |Redo,|  |       |     |       |     |                          |
  |    |stcat|  |       |     |       |     |                          |
  |    +-----+  |       |     |       |     |                          |
  |       |     |       |     |       |     |                          |
  +-------+-----+-------+-----+-------+-----+                          |

                        |                                              |
                        v                                              |
               +-----------------+                                     |

               |   showText()    |                                     |
               +-----------------+                                     |

                        |                                              |
                        +----------------------------------------------+
                            (Loop back for next user operation)


```

# 4.3 Algorithm / Logic

1. Algorithm for push(Stack *s, char text[ ])
* Step 1: Start.
* Step 2: Check if s->top == MAX - 1. If true, print "Stack Overflow" and return.
* Step 3: Increment s->top by 1 (s->top++).
* Step 4: Copy text into s->items[s->top] using strcpy().
* Step 5: Stop.
2. Algorithm for pop(Stack *s, char dest[ ])
* Step 1: Start.
* Step 2: Check if s->top == -1. If true, return 0 (Underflow).
* Step 3: Copy s->items[s->top] into dest using strcpy().
* Step 4: Decrement s->top by 1 (s->top--).
* Step 5: Return 1 (Success).
3. Algorithm for undo()
* Step 1: Start.
* Step 2: If undoStack.top == -1, print "Nothing to Undo!" and go to Step 5.
* Step 3: Call push(&redoStack, currentText).
* Step 4: Call pop(&undoStack, currentText).
* Step 5: Stop.

CHAPTER 5: IMPLEMENTATION


5.1 Development Environment

We developed and tested the entire project in C using Visual Studio Code (VS Code) as our primary IDE and compiled it with the MinGW GCC Compiler. Since C does not have built-in stack containers, we used standard C libraries (<stdio.h>, <stdlib.h>, <string.h>) to build our custom Stack structure and string handling functions. For version control and source code management, we used Git and hosted the repository on GitHub, running the compiled executable locally on a Windows 11 environment.

source code
<h1>Simple Text Editor (Undo & Redo using Stack in C)</h1>

<p>A console-based text editor written in C that demonstrates how the <b>Stack data structure</b> is used to implement <b>Undo</b> and <b>Redo</b> functionality.</p>

<h2>Source Code</h2>

<pre><code>#include &lt;stdio.h&gt;
#include &lt;string.h&gt;

#define MAX 50          
#define SIZE 500        

struct Stack {
    char data[MAX][SIZE];
    int top;
};

struct Stack undoStack, redoStack;
char currentText[SIZE] = "";


void push(struct Stack *s, char str[]) {
    if (s-&gt;top == MAX - 1) {
        printf("Stack Overflow! Cannot save more history.\n");
        return;
    }
    s-&gt;top++;
    strcpy(s-&gt;data[s-&gt;top], str);
}


void pop(struct Stack *s, char str[]) {
    if (s-&gt;top == -1) {
        return;
    }
    strcpy(str, s-&gt;data[s-&gt;top]);
    s-&gt;top--;
}


void writeText() {
    char newText[SIZE];
    printf("Enter text to add: ");
    fgets(newText, SIZE, stdin);
    
    
    newText[strcspn(newText, "\n")] = '\0';

    
    if (strlen(currentText) + strlen(newText) &gt;= SIZE - 1) {
        printf("Text limit reached! Cannot add more.\n");
        return;
    }

    
    push(&amp;undoStack, currentText);

    
    redoStack.top = -1;

    
    strcat(currentText, newText);
    printf("Text added.\n");
}


void undo() {
    if (undoStack.top == -1) {
        printf("Nothing to Undo!\n");
        return;
    }
    push(&amp;redoStack, currentText);
    pop(&amp;undoStack, currentText);
    printf("Undo done.\n");
}


void redo() {
    if (redoStack.top == -1) {
        printf("Nothing to Redo!\n");
        return;
    }
    push(&amp;undoStack, currentText);
    pop(&amp;redoStack, currentText);
    printf("Redo done.\n");
}


void showText() {
    printf("\n-----------------------------\n");
    if (strlen(currentText) == 0) {
        printf("Current Text: [Empty]\n");
    } else {
        printf("Current Text: %s\n", currentText);
    }
    printf("-----------------------------\n");
}

int main() {
    int choice;

   
    undoStack.top = -1;
    redoStack.top = -1;

    printf("=== Simple Text Editor (Undo / Redo using Stack) ===\n");

    while (1) {
        printf("\n1. Write Text\n2. Undo\n3. Redo\n4. Display Text\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &amp;choice);
        getchar(); 

        switch (choice) {
            case 1:
                writeText();
                showText();
                break;
            case 2:
                undo();
                showText();
                break;
            case 3:
                redo();
                showText();
                break;
            case 4:
                showText();
                break;
            case 5:
                printf("Exiting program...\n");
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}</code></pre>

output
Output 
=== Simple Text Editor (Undo / Redo using Stack) ===

1. Write Text
2. Undo
3. Redo
4. Display Text
5. Exit
Enter your choice: 1
Enter text to add: Hello 
Text added.

-----------------------------
Current Text: Hello 
-----------------------------

1. Write Text
2. Undo
3. Redo
4. Display Text
5. Exit
Enter your choice: 1
Enter text to add: BBIT
Text added.

-----------------------------
Current Text: Hello BBIT
-----------------------------

1. Write Text
2. Undo
3. Redo
4. Display Text
5. Exit
Enter your choice: 2
Undo done.

-----------------------------
Current Text: Hello 
-----------------------------

1. Write Text
2. Undo
3. Redo
4. Display Text
5. Exit
Enter your choice: 3
Redo done.

-----------------------------
Current Text: Hello BBIT
-----------------------------

1. Write Text
2. Undo
3. Redo
4. Display Text
5. Exit
Enter your choice: 2
Undo done.

-----------------------------
Current Text: Hello 
-----------------------------

1. Write Text
2. Undo
3. Redo
4. Display Text
5. Exit
Enter your choice: 2
Undo done.

-----------------------------
Current Text: [Empty]
-----------------------------

1. Write Text
2. Undo
3. Redo
4. Display Text
5. Exit
Enter your choice: 2
Nothing to Undo!

-----------------------------
Current Text: [Empty]
-----------------------------

1. Write Text
2. Undo
3. Redo
4. Display Text
5. Exit
Enter your choice: 5
Exiting program...

[Process completed - press Enter]

# 5.2 Database / File Handling Implementation

No external database or file system is used in this version of the project. All document states are created, stored, and retrieved dynamically in primary memory (RAM) using fixed-size 2D character arrays (char items[MAX][TEXT_SIZE]) inside two struct Stack instances (undoStack and redoStack). Data validation is handled before every write and pop operation by checking isFull(), isEmpty(), and TEXT_SIZE limits so that memory is maintained safely without buffer overflows.

# 5.3 Integration of Components

The project integrates three main components inside a single C workflow:
1. User Interface (main function): Displays the menu and captures user commands.
2. Editor Logic (writeText, undo, redo): Acts as the middle layer that coordinates text updates.
3. Stack Storage (push, pop): Handles low-level array indexing and string copying.
Typical Operation Workflow: When a user selects Write Text, main() reads the string using fgets() and passes it to writeText(). writeText() calls push(&undoStack, currentText) to back up the old state, resets redoStack, appends the new text via strcat(), and finally calls displayText() to show the updated output on screen.

# 5.4. Source Code Repository
### Repository URL: https://snehadey09042007-create.github.io/Simulate-an-undo-redo-features-for-text-editor-using-stack/

# CHAPTER 6: TESTING AND VALIDATION
| Test ID | Action Performed | Expected Output | Observed Output | Status |
| :--- | :--- | :--- | :--- | :--- |
| *TC-01* | Choose 1, enter "Hello " | Current text becomes "Hello " | "Hello " displayed on screen | Pass |
| *TC-02* | Choose 1, enter "BBIT" | Current text becomes "Hello BBIT" | "Hello BBIT" displayed on screen | Pass |
| *TC-03* | Choose 2 (Undo) | Reverts text back to "Hello " | "Hello " displayed on screen | Pass |
| *TC-04* | Choose 3 (Redo) | Restores text to "Hello BBIT" | "Hello BBIT" displayed on screen | Pass |
| *TC-05* | Choose 2 (Undo) three times continuously | Reverts to [Empty], then prints "Nothing to Undo!" | Warning shown properly without crash | Pass |
| *TC-06* | Undo once, write "Kolkata", then choose 3 (Redo) | Redo stack resets; Redo prints "Nothing to Redo!" | Warning shown; text stays "Hello Kolkata" | Pass |
| *TC-07* | Enter an invalid menu option like 8 | Prints "Invalid choice! Try again." | Error message shown properly | Pass |


# 6.2 Error Handling and Validation

* Stack Underflow Protection: Before popping any string from undoStack or redoStack, the program checks if top == -1. If the stack is empty, it prints "Nothing to Undo!" or "Nothing to Redo!" instead of reading invalid array indices.
* Stack Overflow Protection: In the push() function, the program checks if top == MAX - 1 (50 steps). If the history limit is reached, it displays "Stack Overflow! Cannot save more history." safely.
* Text Size Limit Check: Before joining new text in writeText(), strlen(currentText) + strlen(newText) is checked against SIZE - 1 (500 characters) so the string never overflows the character array.
* Input Buffer Cleanup: getchar() is placed right after scanf("%d", &choice) so the leftover newline character does not skip the fgets() text input.

# 6.3 Testing Summary

We tested the program using all 7 test cases listed above, covering normal typing, Undo/Redo transitions, empty stack warnings, and invalid menu numbers. During initial testing, fgets() was skipping user input right after scanf(), which we fixed by adding getchar() to clear the input buffer. After fixing that issue, all test cases passed successfully and the program ran smoothly without any crashes.

# CHAPTER 7: CONCLUSION AND FUTURE SCOPE


# 7.1 Conclusion

In this project, we successfully built a console-based Text Editor simulation in C that performs Undo and Redo operations using the Stack data structure. By writing our own Stack structure along with push() and pop() functions from scratch, we practically implemented the Last-In, First-Out (LIFO) principle. All our main objectives—including instant state recovery, timeline resetting when new text is added after an undo, and proper underflow/overflow error handling—were achieved. One honest limitation of our current version is that it uses fixed-size arrays (MAX = 50 and SIZE = 500), which limits the maximum number of undo steps and total document length.

# 7.2 Future Scope

* Enhancement 1: Replace the static array stack with a Dynamic Linked List Stack using malloc() and free() so users can perform unlimited Undo and Redo steps without hitting a fixed limit.
* Enhancement 2: Add File Handling (FILE *fp) using fopen(), fprintf(), and fgets() so users can open existing .txt files, edit them, and save their final work permanently on the computer.
* Enhancement 3: Add a Delete / Backspace feature so users can also erase words or characters and use Undo/Redo to recover deleted text.
