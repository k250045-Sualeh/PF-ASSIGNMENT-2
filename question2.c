#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PRODUCTS 4
#define MAX_NAME_LEN 50
#define MAX_CNIC_LEN 20

void getCustomerInfo(char name[], char cnic[]) {
    getchar(); // clear buffer
    printf("\nEnter Customer Name: ");
    fgets(name, MAX_NAME_LEN, stdin);
    name[strcspn(name, "\n")] = '\0'; // remove newline

    printf("Enter CNIC: ");
    fgets(cnic, MAX_CNIC_LEN, stdin);
    cnic[strcspn(cnic, "\n")] = '\0';

    printf("Customer info saved successfully!\n");
}

void displayInv(int code[], int qty[], float price[], int count) {
    printf("\nProduct Code\tQuantity\tPrice per Product\n");
    for (int i = 0; i < count; i++) {
        printf("%03d\t\t%d\t\t%.2f\n", code[i], qty[i], price[i]);
    }
}

void addToCart(int codes[], int stock[], float prices[], int cartCode[],
               int cartQty[], float cartPrice[], int *cartCount) {
    int code, qty, found = 0;

    printf("\nEnter Product Code to Add: ");
    scanf("%d", &code);
    printf("Enter Quantity: ");
    scanf("%d", &qty);
    getchar(); // clear newline

    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (codes[i] == code) {
            found = 1;
            if (stock[i] >= qty) {
                stock[i] -= qty;  // update inventory
                cartCode[*cartCount] = code;
                cartQty[*cartCount] = qty;
                cartPrice[*cartCount] = prices[i];
                (*cartCount)++;
                printf("Item added to cart successfully!\n");
            } else {
                printf("Error: Not enough stock available.\n");
            }
            break;
        }
    }

    if (!found)
        printf("Invalid product code.\n");
}

float calcTotal(int cartQty[], float cartPrice[], int cartCount, int *discApplied) {
    char ans[10], promo[20];
    float total = 0;

    getchar(); // clear buffer
    for (int i = 0; i < cartCount; i++)
        total += cartQty[i] * cartPrice[i];

    printf("\nTotal Bill: %.2f\n", total);
    printf("Do you have a promo code? (yes/no): ");
    fgets(ans, sizeof(ans), stdin);
    ans[strcspn(ans, "\n")] = '\0';

    if (strcmp(ans, "yes") == 0 || strcmp(ans, "YES") == 0) {
        printf("Enter promo code: ");
        fgets(promo, sizeof(promo), stdin);
        promo[strcspn(promo, "\n")] = '\0';

        if (strcmp(promo, "Eid2025") == 0) {
            total *= 0.75;
            *discApplied = 1;
            printf("Promo code applied! 25%% discount added.\n");
        } else {
            printf("Invalid promo code.\n");
        }
    }
    printf("Final Total: %.2f\n", total);
    return total;
}

void showInv(char name[], char cnic[], float total, int discApplied) {
    printf("\n=== INVOICE ===\n");
    printf("Customer: %s\n", name);
    printf("CNIC: %s\n", cnic);

    if (discApplied)
        printf("Discount applied! Final Bill: %.2f\n", total);
    else
        printf("No discount. Final Bill: %.2f\n", total);
}

int main() {
    int codes[MAX_PRODUCTS] = {1, 2, 3, 4};
    int qty[MAX_PRODUCTS] = {50, 10, 20, 8};
    float price[MAX_PRODUCTS] = {100, 200, 300, 150};

    int count = 4;
    int cartCode[50];
    int cartQty[50];
    float cartPrice[50];
    int cartCount = 0;
    int infoSaved = 0;
    int discApplied = 0;
    float total = 0;
    char name[50] = "";
    char cnic[20] = "";
    char input[10];
    int choice = 0;

    printf("===== Supermarket Management System =====\n");

    while (1) {
        printf("\nMenu:\n");
        printf("1. Enter Customer Info\n");
        printf("2. Display Inventory\n");
        printf("3. Add to Cart\n");
        printf("4. Display Total Bill\n");
        printf("5. Show Invoice\n");
        printf("6. Exit\n");
        printf("Enter choice: ");

        fgets(input, sizeof(input), stdin);
        choice = atoi(input);

        switch (choice) {
            case 1:
                getCustomerInfo(name, cnic);
                infoSaved = 1;
                break;

            case 2:
                displayInv(codes, qty, price, count);
                break;

            case 3:
                if (!infoSaved)
                    printf("Enter customer info first!\n");
                else
                    addToCart(codes, qty, price, cartCode, cartQty, cartPrice, &cartCount);
                break;

            case 4:
                if (cartCount == 0)
                    printf("Cart is empty!\n");
                else
                    total = calcTotal(cartQty, cartPrice, cartCount, &discApplied);
                break;

            case 5:
                if (!infoSaved)
                    printf("Enter customer info first!\n");
                else
                    showInv(name, cnic, total, discApplied);
                break;

            case 6:
                printf("Exiting. Thank you!\n");
                return 0;

            default:
                printf("Invalid choice! Please enter 1–6.\n");
        }
    }
}
