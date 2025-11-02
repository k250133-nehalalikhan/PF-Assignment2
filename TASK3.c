#include <stdio.h>

#define ROWS 3
#define COLS 3

void updateSector(int grid[ROWS][COLS]);
void querySector(int grid[ROWS][COLS]);
void diagnostic(int grid[ROWS][COLS]);

int main() {
    int grid[ROWS][COLS] = {0}; 
    int choice;
    do {
        printf("\n-- Power Grid Menu --\n");
        printf("1. Update Sector\n2. Query Sector\n3. System Diagnostic\n4. Exit\nChoice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: updateSector(grid); 
            break;
            case 2: querySector(grid); 
            break;
            case 3: diagnostic(grid); 
            break;
        }
    } while(choice != 4);
    return 0;
}

void updateSector(int grid[ROWS][COLS]) {
    int r, c, flag, val;
    printf("Sector (row col): "); 
    scanf("%d%d", &r, &c);
    printf("Flag (0=Power, 1=Overload, 2=Maint): "); 
    scanf("%d", &flag);
    printf("Set (1)/Clear (0): "); 
    scanf("%d", &val);
    if(val)
        grid[r][c] |= (1 << flag);  
    else
        grid[r][c] &= ~(1 << flag);  
}

void querySector(int grid[ROWS][COLS]) {
    int r, c, v;
    printf("Sector (row col): "); 
    scanf("%d%d", &r, &c);
    v = grid[r][c];
    printf("Power: %s, Overload: %s, Maintenance: %s\n",
        (v & 1) ? "ON" : "OFF",
        (v & 2) ? "YES" : "NO",
        (v & 4) ? "YES" : "NO");
}

void diagnostic(int grid[ROWS][COLS]) {
    int overload = 0, maint = 0;
    for(int i = 0; i < ROWS; i++)
        for(int j = 0; j < COLS; j++) {
            if(grid[i][j] & 2) overload++;
            if(grid[i][j] & 4) maint++;
        }
    printf("Overloaded sectors: %d, Under maintenance: %d\n", overload, maint);
}
