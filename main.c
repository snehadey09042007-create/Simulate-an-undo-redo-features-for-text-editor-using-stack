
#include <stdio.h>
#include <string.h>

#define MAX 50          
#define SIZE 500        

struct Stack {
    char data[MAX][SIZE];
    int top;
};

struct Stack undoStack, redoStack;
char currentText[SIZE] = "";


void push(struct Stack *s, char str[]) {
    if (s->top == MAX - 1) {
        printf("Stack Overflow! Cannot save more history.\n");
        return;
    }
    s->top++;
    strcpy(s->data[s->top], str);
}


void pop(struct Stack *s, char str[]) {
    if (s->top == -1) {
        return;
    }
    strcpy(str, s->data[s->top]);
    s->top--;
}


void writeText() {
    char newText[SIZE];
    printf("Enter text to add: ");
    fgets(newText, SIZE, stdin);
    
    
    newText[strcspn(newText, "\n")] = '\0';

    
    if (strlen(currentText) + strlen(newText) >= SIZE - 1) {
        printf("Text limit reached! Cannot add more.\n");
        return;
    }

    
    push(&undoStack, currentText);

    
    redoStack.top = -1;

    
    strcat(currentText, newText);
    printf("Text added.\n");
}


void undo() {
    if (undoStack.top == -1) {
        printf("Nothing to Undo!\n");
        return;
    }
    push(&redoStack, currentText);
    pop(&undoStack, currentText);
    printf("Undo done.\n");
}


void redo() {
    if (redoStack.top == -1) {
        printf("Nothing to Redo!\n");
        return;
    }
    push(&undoStack, currentText);
    pop(&redoStack, currentText);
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
        scanf("%d", &choice);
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
}
