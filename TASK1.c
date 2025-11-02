#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

void addBook(int isbns[], char titles[][50], float prices[], int quantities[], int *count);
void processSale(int isbns[], int quantities[], int count);
void lowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int count);

int main() {
    int isbns[MAX_BOOKS], quantities[MAX_BOOKS], count = 0;
    char titles[MAX_BOOKS][50];
    float prices[MAX_BOOKS];
    int choice;
    do {
        printf("\n--- Liberty Books ---\n");
        printf("1. Add New Book\n2. Process Sale\n3. Low-Stock Report\n4. Exit\nChoice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: addBook(isbns, titles, prices, quantities, &count);
            break;
            case 2: processSale(isbns, quantities, count);
            break;
            case 3: lowStockReport(isbns, titles, prices, quantities, count);
            break;
        }
    } while(choice != 4);
    return 0;
}

void addBook(int isbns[], char titles[][50], float prices[], int quantities[], int *count) {
    int isbn, dup = 0;
    printf("Enter ISBN: "); 
    scanf("%d", &isbn);
    for(int i=0; i<*count; i++) if(isbns[i]==isbn) dup=1;
    if(dup) { printf("Book already exists.\n"); return; }
    isbns[*count] = isbn;
    printf("Enter title: "); 
    scanf(" %[^\n]", titles[*count]);
    printf("Enter price: "); 
    scanf("%f", &prices[*count]);
    printf("Enter quantity: "); 
    scanf("%d", &quantities[*count]);
    (*count)++;
    printf("Book added successfully.\n");
}

void processSale(int isbns[], int quantities[], int count) {
    int isbn, idx=-1, qty;
    printf("ISBN: "); 
    scanf("%d", &isbn);
    for(int i=0; i<count; i++)
        if(isbns[i]==isbn) idx=i;
    if(idx==-1) { 
        printf("Not found.\n"); return; 
    }
    printf("Qty to sell: "); 
    scanf("%d", &qty);
    if(qty>quantities[idx]) printf("Not enough stock!\n");
    else { quantities[idx] -= qty; printf("Sale processed.\n"); }
}

void lowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int count) {
    printf("\nLow Stock Books:\n");
    for(int i=0; i<count; i++)
        if(quantities[i]<5)
            printf("ISBN: %d, Title: %s, Price: %.2f, Qty: %d\n", isbns[i], titles[i], prices[i], quantities[i]);
}
