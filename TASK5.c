#include <stdio.h>
#include <string.h>

void encodeMessage(char message[]);
void decodeMessage(char message[]);
void toggleBits(char *msg);

int main() {
    int choice;
    char msg[200];
    do {
        printf("\n-- TCS Secure Message --\n");
        printf("1. Encode Message\n2. Decode Message\n3. Exit\nChoice: ");
        scanf("%d", &choice);
        getchar(); 
        if (choice == 1) {
            printf("Enter message: ");
            fgets(msg, sizeof(msg), stdin);
            size_t len = strlen(msg);
            if (len > 0 && msg[len-1] == '\n') msg[len-1] = '\0';
            encodeMessage(msg);
        } else if (choice == 2) {
            printf("Encoded message: ");
            fgets(msg, sizeof(msg), stdin);
            size_t len = strlen(msg);
            if (len > 0 && msg[len-1] == '\n') msg[len-1] = '\0';
            decodeMessage(msg);
        }
    } while(choice != 3);
    return 0;
}

void encodeMessage(char message[]) {
    int len = strlen(message);
    
    for(int i = 0; i < len/2; i++) {
        char t = message[i];
        message[i] = message[len-1-i];
        message[len-1-i] = t;
    }
    
    toggleBits(message);
    printf("Encoded: %s\n", message);
}

void decodeMessage(char message[]) {
    
    toggleBits(message);
    int len = strlen(message);
    
    for(int i = 0; i < len/2; i++) {
        char t = message[i];
        message[i] = message[len-1-i];
        message[len-1-i] = t;
    }
    printf("Decoded: %s\n", message);
}

void toggleBits(char *msg) {
    for(int i = 0; msg[i] != '\0'; i++) {
        msg[i] ^= (1 << 2); 
        msg[i] ^= (1 << 5); 
    }
}
