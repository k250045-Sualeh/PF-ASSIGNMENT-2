#include<stdio.h>

#define ROWS 5
#define COLMS 5

#define POWBIT 0
#define OVRLOAD_BIT 1
#define MAINT_BIT 2

void updatesector(int grid[ROWS][COLMS]){
    int rows,coloumns,flag,action;
    printf("\n Enter sector coordinates(row coloumn): ");
    scanf("%d %d", &rows,&coloumns);

     if (rows < 0 || rows>= ROWS || coloumns < 0 || coloumns >= COLMS) {
        printf("Invalid coordinates!\n");
        return;
    }
    printf("Select flag to update:\n");
    printf("0. Power Status\n1. Overload Warning\n2. Maintenance Required\n");
    printf("Enter flag number: ");
    scanf("%d", &flag);

    if (flag < 0 || flag > 2) {
        printf("Invalid flag!\n");
        return;
    }

    printf("Enter action (1 = Set / 0 = Clear): ");
    scanf("%d", &action);

    if (action == 1)
        grid[rows][coloumns] |= (1 << flag);  // Set the bit
    else
        grid[rows][coloumns] &= ~(1 << flag); // Clear the bit

    printf("Sector (%d,%d) updated successfully.\n", rows, coloumns);
}

void query(int grid[ROWS][COLMS]){
	int coloumns, rows, sector;
	printf("Enter Row  Number 0-7: ");
	scanf("%d", &rows);
	if(rows> ROWS || rows < 0){
		printf("Invalid Row Number\n");
		return;
	}
	printf("Enter Column  Number 0-7: ");
	scanf("%d", &coloumns);
	if(coloumns > COLMS || coloumns < 0){
		printf("Invalid Column Number\n");
		return;
	}
	sector = grid[rows][coloumns];
	printf("\nSector status\n");
	if(sector & 1){
		printf("Power Status: ON\n");
	}
	else{
		printf("Power Status: OFF\n");
	}
	if(sector & 2){
		printf("Overload Warning: Overloaded\n");
	}
	else{
		printf("Overload Warning: Normal\n");
	}
	if(sector & 4){
		printf("Maintenance Required: Yes\n");
	}
	else{
		printf("Maintenance Required: No\n");
	}
}
void runDiagnostic(int grid[ROWS][COLMS]) {
    int overloadCount = 0, maintenanceCount = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLMS; j++) {
            if (grid[i][j] & (1 << OVRLOAD_BIT))
                overloadCount++;
            if (grid[i][j] & (1 << MAINT_BIT))
                maintenanceCount++;
        }
    }
    printf("\nSystem Diagnostic Report:\n");
    printf("Total Sectors Overloaded: %d\n", overloadCount);
    printf("Total Sectors Requiring Maintenance: %d\n", maintenanceCount);
}
void displayStatus(int status) {
    printf("Power: %s\n", (status & (1 << POWBIT)) ? "ON" : "OFF");
    printf("Overload: %s\n", (status & (1 << OVRLOAD_BIT)) ? "YES" : "NO");
    printf("Maintenance Required: %s\n", (status & (1 << MAINT_BIT)) ? "YES" : "NO");
    printf("Encoded Value: %d (Binary: ", status);

    // Print binary form
    for (int bit = 2; bit >= 0; bit--)
        printf("%d", (status >> bit) & 1);
    printf(")\n");
}

// Debug helper: prints full grid values
void printGrid(int grid[ROWS][COLMS]) {
    printf("\nCurrent Grid Status (encoded integers):\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLMS; j++) {
            printf("%d\t", grid[i][j]);
        }
        printf("\n");
    }
}
int main(){
    int grid[ROWS][COLMS]={0};
    int choice;

    printf("===IESCO power grid monitoring system===\n");

    while(1){
        printf("\nMENU:\n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Display Full Grid (Debug)\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                updateSector(grid);
                break;
            case 2:
                querySector(grid);
                break;
            case 3:
                runDiagnostic(grid);
                break;
            case 4:
                printGrid(grid);
                break;
            case 5:
                printf("Exiting system...\n");
                return 0;
            default:
                printf("Invalid choice. Try again.\n");
        }
    }
}

