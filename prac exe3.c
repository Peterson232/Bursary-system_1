#include <stdio.h>
#include <stdlib.h>

struct Item {
    char name[40];
    int quantity;
    float unitPrice;
};

struct Sale {
    char customerName[50];
    char date[20];
    int itemCount;
    struct Item items[10];
};

void addSale() {
    struct Sale s;
    FILE *fp;
    float grandTotal = 0;

    printf("\nEnter customer name: ");
    scanf(" %[^\n]", s.customerName);

    printf("Enter date of purchase (DD/MM/YYYY): ");
    scanf(" %[^\n]", s.date);

    printf("Enter number of items (max 10): ");
    scanf("%d", &s.itemCount);

    for (int i = 0; i < s.itemCount; i++) {
        printf("\nItem %d name: ", i + 1);
        scanf(" %[^\n]", s.items[i].name);

        printf("Quantity: ");
        scanf("%d", &s.items[i].quantity);

        printf("Cost per unit: ");
        scanf("%f", &s.items[i].unitPrice);
    }

    fp = fopen(s.customerName, "w");
    if (fp == NULL) {
        printf("Error saving record.\n");
        return;
    }

    fprintf(fp, "VEHICLE PART SHOP INVOICE\n");
    fprintf(fp, "-----------------------------\n");
    fprintf(fp, "Customer Name: %s\n", s.customerName);
    fprintf(fp, "Date: %s\n\n", s.date);

    fprintf(fp, "Item\tQty\tUnit Price\tTotal\n");
    fprintf(fp, "------------------------------------------\n");

    for (int i = 0; i < s.itemCount; i++) {
        float total = s.items[i].quantity * s.items[i].unitPrice;
        grandTotal += total;

        fprintf(fp, "%s\t%d\t%.2f\t\t%.2f\n",
                s.items[i].name,
                s.items[i].quantity,
                s.items[i].unitPrice,
                total);
    }

    fprintf(fp, "------------------------------------------\n");
    fprintf(fp, "GRAND TOTAL: %.2f\n", grandTotal);

    fclose(fp);
    printf("\nSale record saved successfully.\n");
}

void generateInvoice() {
    char filename[50];
    FILE *fp;
    char ch;

    printf("\nEnter customer name to generate invoice: ");
    scanf(" %[^\n]", filename);

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Invoice not found.\n");
        return;
    }

    printf("\n----- CUSTOMER INVOICE -----\n");
    while ((ch = fgetc(fp)) != EOF) {
        putchar(ch);
    }

    fclose(fp);
}

int main() {
    int choice;

    do {
        printf("\n===== VEHICLE PART SHOP SYSTEM =====");
        printf("\n1. Add sale record");
        printf("\n2. Generate invoice");
        printf("\n3. Exit");
        printf("\nChoose option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addSale();
                break;

            case 2:
                generateInvoice();
                break;

            case 3:
                printf("Program terminated.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 3);

    return 0;
}

