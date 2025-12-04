#include <stdio.h>
#include <string.h>

struct Item {
    char name[50];
    int price;
};

struct Item menu[] = {
    {"Burger", 120},
    {"Pizza", 250},
    {"Sandwich", 80},
    {"Fries", 60}
};

int main() {
    int choice, qty, total = 0;
    FILE *fp;

    printf("\n===== FOOD DELIVERY APP (C PROJECT) =====\n");
    printf("Available Restaurants:\n");
    printf("1. KFC\n2. Domino's\n3. Burger King\n");

    printf("\nSelect restaurant (1-3): ");
    int restaurant;
    scanf("%d", &restaurant);

    printf("\n---- MENU ----\n");
    for (int i = 0; i < 4; i++) {
        printf("%d. %s - Rs %d\n", i + 1, menu[i].name, menu[i].price);
    }

    fp = fopen("orders.txt", "a");

    fprintf(fp, "\nNew Order:\nRestaurant: %d\n", restaurant);

    while (1) {
        printf("\nEnter item number to order (1-4): ");
        scanf("%d", &choice);

        if (choice < 1 || choice > 4) {
            printf("Invalid choice!\n");
            continue;
        }

        printf("Enter quantity: ");
        scanf("%d", &qty);

        int itemTotal = menu[choice - 1].price * qty;
        total += itemTotal;

        fprintf(fp, "%s x %d = %d\n", menu[choice - 1].name, qty, itemTotal);

        printf("\nAdd more items? (1=yes, 0=no): ");
        int more;
        scanf("%d", &more);
        if (!more) break;
    }

    fprintf(fp, "Total Bill = %d\n------------------------\n", total);
    fclose(fp);

    printf("\nYour Total Bill = Rs %d\n", total);
    printf("Order saved to 'orders.txt'\n");

    return 0;
}