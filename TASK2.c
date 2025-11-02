#include <stdio.h>
#include <string.h>

#define PRODUCTS 4

struct Product { int code, qty; float price; } inventory[PRODUCTS] = {
    {1, 50, 100},
    {2, 10, 200},
    {3, 20, 300},
    {4, 8, 150}
};

struct CartItem { int code, qty; } cart[20];
int cartCount = 0;
char custName[50], custCNIC[20];

void inputCustomer();
void displayInventory();
void addToCart();
void showBill();
void printInvoice();

int main() {
    int choice;
    do {
        printf("\n--- Supermarket Menu ---\n");
        printf("1. Customer Info\n2. Display Inventory\n3. Add Item to Cart\n4. Show Bill\n5. Print Invoice\n6. Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: inputCustomer(); break;
            case 2: displayInventory(); break;
            case 3: addToCart(); break;
            case 4: showBill(); break;
            case 5: printInvoice(); break;
        }
    } while (choice != 6);
    return 0;
}

void inputCustomer() {
    printf("Name: ");  scanf(" %49[^\n]", custName);
    printf("CNIC: ");  scanf(" %19[^\n]", custCNIC);
}

void displayInventory() {
    printf("\nCode  Qty  Price\n");
    for (int i = 0; i < PRODUCTS; i++)
        printf("%03d   %d   %.2f\n", inventory[i].code, inventory[i].qty, inventory[i].price);
}

void addToCart() {
    int code, qty, idx = -1;
    printf("Product code: "); scanf("%d", &code);
    for (int i = 0; i < PRODUCTS; i++)
        if (inventory[i].code == code) idx = i;
    if (idx == -1) {
        printf("Invalid.\n"); return;
    }
    printf("Quantity: "); scanf("%d", &qty);
    if (qty > inventory[idx].qty) {
        printf("Not enough stock.\n"); return;
    }
    cart[cartCount].code = code; cart[cartCount].qty = qty;
    cartCount++;
    inventory[idx].qty -= qty;
    printf("Added to cart.\n");
}

void showBill() {
    float sum = 0;
    for (int i = 0; i < cartCount; i++) {
        int idx = -1;
        for (int j = 0; j < PRODUCTS; j++)
            if (inventory[j].code == cart[i].code) idx = j;
        sum += cart[i].qty * inventory[idx].price;
    }
    char code[20];
    printf("Enter promocode (Eid2025 for 25%% off): ");
    scanf(" %19[^\n]", code);
    if (strcmp(code, "Eid2025") == 0)
        printf("Total: %.2f\nDiscounted: %.2f\n", sum, sum * 0.75);
    else
        printf("Total: %.2f\nDiscounted: %.2f\n", sum, sum); 
}

void printInvoice() {
    float sum = 0;
    for (int i = 0; i < cartCount; i++) {
        int idx = -1;
        for (int j = 0; j < PRODUCTS; j++)
            if (inventory[j].code == cart[i].code) idx = j;
        sum += cart[i].qty * inventory[idx].price;
    }
    char code[20];
    printf("Promocode: ");
    scanf(" %19[^\n]", code);
    printf("Customer: %s, CNIC: %s\n", custName, custCNIC);
    printf("Items:\n");
    for (int i = 0; i < cartCount; i++)
        printf("Code: %03d Qty: %d\n", cart[i].code, cart[i].qty);

    float discounted = sum;
    if (strcmp(code, "Eid2025") == 0) discounted = sum * 0.75;

    printf("Original Total: %.2f\n", sum);
    printf("Discounted Total: %.2f\n", discounted);
}
