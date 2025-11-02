#include <stdio.h>
#define MAX 100

void push(int stack[], int *top);
void pop(int stack[], int *top);
void peek(int stack[], int top);
void display(int stack[], int top);

int main() {
    int stack[MAX];     
    int top = -1;        
    int ch;
    do {
        printf("\n-- Stack Menu --\n");
        printf("1. PUSH\n2. POP\n3. PEEK\n4. DISPLAY\n5. EXIT\nChoice: ");
        scanf("%d", &ch);
        switch(ch) {
            case 1: push(stack, &top); 
            break;
            case 2: pop(stack, &top); 
            break;
            case 3: peek(stack, top); 
            break;
            case 4: display(stack, top); 
            break;
        }
    } while(ch != 5);
    return 0;
}

void push(int stack[], int *top) {
    if(*top == MAX - 1) {
        printf("Overflow!\n");
        return;
    }
    int x;
    printf("Value: ");
    scanf("%d", &x);
    stack[++(*top)] = x;                    
}

void pop(int stack[], int *top) {
    if(*top == -1) {                         
        printf("Underflow!\n");
        return;
    }
    printf("Popped: %d\n", stack[(*top)--]); 
}

void peek(int stack[], int top) {
    if(top == -1) {
        printf("Empty!\n");
        return;
    }
    printf("Top: %d\n", stack[top]);         
}

void display(int stack[], int top) {
    if(top == -1) {
        printf("Empty!\n");
        return;
    }
    for(int i = top; i >= 0; i--)
        printf("%d ", stack[i]);              
    printf("\n");
}
