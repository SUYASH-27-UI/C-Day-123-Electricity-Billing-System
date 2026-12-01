#include <stdio.h>
#include <stdlib.h>

struct Customer {
    int id;
    char name[50];
    int units;
    float bill;
};

float calculateBill(int units) {
    float amount = 0;

    if (units <= 100) {
        amount = units * 1.50;
    }
    else if (units <= 200) {
        amount = (100 * 1.50) +
                 ((units - 100) * 2.50);
    }
    else {
        amount = (100 * 1.50) +
                 (100 * 2.50) +
                 ((units - 200) * 4.00);
    }

    return amount;
}

void generateBill() {
    struct Customer c;

    printf("\nEnter customer ID: ");
    scanf("%d", &c.id);

    printf("Enter customer name: ");
    scanf(" %49[^\n]", c.name);

    printf("Enter electricity units: ");
    scanf("%d", &c.units);

    if (c.units < 0) {
        printf("Units cannot be negative!\n");
        return;
    }

    c.bill = calculateBill(c.units);

    FILE *file = fopen("bills.txt", "a");

    if (file == NULL) {
        printf("Unable to open file!\n");
        return;
    }

    fprintf(file, "%d,%s,%d,%.2f\n",
            c.id, c.name, c.units, c.bill);

    fclose(file);

    printf("\n----- ELECTRICITY BILL -----\n");
    printf("Customer ID: %d\n", c.id);
    printf("Customer Name: %s\n", c.name);
    printf("Units Consumed: %d\n", c.units);
    printf("Total Bill: Rs. %.2f\n", c.bill);
}

void viewBills() {
    struct Customer c;

    FILE *file = fopen("bills.txt", "r");

    if (file == NULL) {
        printf("\nNo bills available!\n");
        return;
    }

    printf("\n----- SAVED CUSTOMER BILLS -----\n");

    while (fscanf(file, "%d,%49[^,],%d,%f",
                  &c.id, c.name, &c.units, &c.bill) == 4) {

        printf("\nCustomer ID: %d\n", c.id);
        printf("Name: %s\n", c.name);
        printf("Units: %d\n", c.units);
        printf("Bill: Rs. %.2f\n", c.bill);
    }

    fclose(file);
}

int main() {
    int choice;

    do {
        printf("\n===== ELECTRICITY BILLING SYSTEM =====\n");
        printf("1. Generate New Bill\n");
        printf("2. View Saved Bills\n");
        printf("3. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                generateBill();
                break;

            case 2:
                viewBills();
                break;

            case 3:
                printf("Exiting System...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 3);

    return 0;
}
